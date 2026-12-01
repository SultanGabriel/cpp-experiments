//
// Created by sulta on 16/10/2026.
//

#ifndef SX_WORLD_SPHERE_WORKSPACE_GAMEENGINE_H
#define SX_WORLD_SPHERE_WORKSPACE_GAMEENGINE_H


// ============================================================================
// Standard library includes
// ============================================================================

#include <cstdint>         // std::uint8_t, std::uint32_t
#include <memory>          // std::unique_ptr, std::make_unique
#include <typeindex>       // std::type_index
#include <unordered_map>   // std::unordered_map
#include <vector>          // std::vector


// ============================================================================
// SXFS includes
// ============================================================================

#include "IGameModule.h"
#include "engine/engine_definitions.h"


// ============================================================================
// Forward declarations
// ============================================================================

// Forward declaration:
//
// This tells the compiler:
//
//     "There is a class called SaveSession.
//      You do not need to know its complete definition yet."
//
// This works here because GameEngine only STORES a pointer-like object to it:
//
//     std::unique_ptr<SaveSession>
//
// The full SaveSession definition will still be needed in the .cpp file,
// especially when the GameEngine destructor is compiled.
//
// WHY DO THIS?
//
// It avoids including save_session.h in every file that includes
// game_engine.h.
//
// This reduces compile dependencies and prevents headers from becoming
// unnecessarily entangled.
//
// IMPORTANT:
// Because _session is std::unique_ptr<SaveSession>, keeping the GameEngine
// destructor declared here and DEFINED IN THE .CPP is the correct pattern.
// At the point the destructor is defined, SaveSession must be a complete type.
//
class SaveSession;


// ============================================================================
// sxGameEngine
// ============================================================================
//
// THE IMPORTANT MENTAL MODEL:
//
// GameEngine RUNS the game.
//
// It owns:
//
//     - the active SaveSession;
//     - authoritative simulation time;
//     - simulation progression;
//     - module lifetime;
//     - module orchestration;
//     - eventually coordinated write / transaction boundaries.
//
// Modules own their own DOMAIN RULES.
//
// Example:
//
//     GameEngine knows WHEN the market is simulated.
//
//     MarketModule knows HOW prices and stock change.
//
//
// Ownership:
//
//     GameEngine
//         |
//         +-- owns SaveSession
//         |
//         +-- owns FinanceModule
//         +-- owns MarketModule
//         +-- owns AircraftModule
//         ...
//
// Each module may keep a NON-OWNING reference/pointer back to this GameEngine.
//
// Do NOT create shared ownership between engine and modules.
//
class sxGameEngine
{
public:
    // ========================================================================
    // Construction / destruction
    // ========================================================================

    // Constructor:
    //
    // Keep this boring.
    //
    // It should create an EMPTY GameEngine object with safe default state.
    //
    // Do NOT:
    //
    //     - open databases;
    //     - initialize modules;
    //     - advance simulation;
    //     - perform save reads.
    //
    // Real startup belongs in initialize().
    //
    sxGameEngine();


    // Destructor:
    //
    // Define this OUT OF LINE in game_engine.cpp.
    //
    // This is important because SaveSession is only forward declared here.
    //
    // At destruction time std::unique_ptr<SaveSession> needs the complete
    // SaveSession type.
    //
    // Ideally most cleanup happens automatically through RAII:
    //
    //     modules_ destroyed automatically
    //     _session destroyed automatically
    //
    // Do not write manual `delete`.
    //
    ~sxGameEngine(); // Fixme add this destructor


    // Copying the GameEngine should almost certainly be forbidden.
    //
    // Why?
    //
    // There should not suddenly be two GameEngines claiming ownership of one
    // running save/session/module universe.
    //
    // TODO:
    // Consider explicitly deleting copy constructor + copy assignment:
    //
    sxGameEngine(const sxGameEngine&) = delete;
    sxGameEngine& operator=(const sxGameEngine&) = delete;
    //


    // ========================================================================
    // Engine lifetime
    // ========================================================================

    // initialize(...)
    //
    // Starts one running SXFS game engine around an already prepared/openable
    // SaveSession.
    //
    // Expected broad lifecycle:
    //
    //     1. Require current engine state == Empty
    //
    //     2. Set:
    //
    //            state_ = sxGameEngineState::Initializing;
    //
    //     3. Take ownership of SaveSession
    //
    //     4. Load ENGINE-owned core state:
    //
    //            current simulation day
    //            current simulation hour / position
    //            possibly world seed or similar engine-level values
    //
    //     5. registerModules()
    //
    //     6. attachModules()
    //
    //     7. validateModules()
    //
    //     8. initializeModules()
    //
    //     9. Set state = Ready
    //
    // FAILURE:
    //
    // Any mandatory stage that fails should stop initialization.
    //
    // Do NOT blindly continue and return true.
    //
    // The exact cleanup/recovery strategy can stay simple initially:
    //
    //     log failure
    //     state_ = Failed
    //     return false
    //
    // NOTE:
    // Passing unique_ptr BY VALUE means ownership is transferred into this
    // function.
    //
    // The caller will normally use:
    //
    //     engine.initialize(std::move(saveSession));
    //
    // You'll learn std::move when implementing this part.
    //
    bool initialize(std::unique_ptr<SaveSession> session);


    // shutdown()
    //
    // Gracefully stops the running GameEngine.
    //
    // Conceptually:
    //
    //     Ready / Failed
    //          |
    //          v
    //     ShuttingDown
    //
    // Eventually this may:
    //
    //     - prevent new simulation operations;
    //     - allow modules to clean up runtime resources if necessary;
    //     - clear modules;
    //     - release SaveSession;
    //     - reset simulation state;
    //     - return state to Empty.
    //
    // IMPORTANT:
    //
    // Do not manually cleanup things that unique_ptr/vector already destroy
    // correctly.
    //
    void shutdown();


    // ========================================================================
    // Engine state queries
    // ========================================================================

    // state()
    //
    // Prefer exposing engine state through a getter rather than making the
    // member itself public.
    //
    // The caller should be able to ASK:
    //
    //     engine.state()
    //
    // but should NOT be able to do:
    //
    //     engine.state_ = Whatever;
    //
    // Only GameEngine should control its own lifecycle.
    //
    sxGameEngineState state() const;


    // TODO Optional convenience helpers for later:
    //
    // bool isReady() const;
    // bool isSimulating() const;
    // bool isInitialized() const;
    //
    // Add only if they make call sites genuinely clearer.


    // ========================================================================
    // Simulation state queries
    // ========================================================================

    // currentDay()
    //
    // Returns the authoritative game day currently owned by GameEngine.
    //
    // This is READ ONLY to callers.
    //
    // There should deliberately be NO:
    //
    //     setCurrentDay(...)
    //
    // Modules and UI do not decide when time advances.
    // GameEngine does.
    //
    SimulationDay currentDay() const;


    // currentHour()
    //
    // Returns the current simulation hour within currentDay().
    //
    // Valid engine state should keep this in range 0..23.
    //
    SimulationHour currentHour() const;


    // FUTURE:
    //
    // Once SimulationTime is settled, this may be cleaner:
    //
    //     SimulationTime currentSimulationTime() const;
    //
    // Then callers cannot accidentally read the day and hour across two
    // different simulation transitions.


    // ========================================================================
    // Simulation control
    // ========================================================================

    // advanceDay()
    //
    // THIS IS ONE OF THE CENTRAL GAMEENGINE FUNCTIONS.
    //
    // This is not simply:
    //
    //     currentDay_++;
    //
    // The engine owns the complete simulation lifecycle.
    //
    // Expected conceptual flow:
    //
    //     require state == Ready
    //
    //     state = Simulating
    //
    //     begin one coordinated save transaction
    //
    //     beginSimulationDay()
    //
    //     for each hour 0 .. 23:
    //
    //         currentHour_ = hour
    //
    //         simulateHour(hour)
    //
    //             -> call applicable game modules
    //             -> modules calculate/update their domain state
    //
    //     completeSimulationDay()
    //
    //     persist authoritative new simulation state
    //
    //     commit transaction
    //
    //     state = Ready
    //
    //
    // If anything fails:
    //
    //     rollback
    //     don't partially advance the game day
    //     return false
    //
    //
    // IMPORTANT SXFS INVARIANT:
    //
    // A failed simulation must not produce:
    //
    //     market advanced to Day 5
    //     finance still Day 4
    //     save metadata says Day 6
    //
    // The engine exists partly to prevent exactly that.
    //
    bool advanceDay();


    // ========================================================================
    // Module management
    // ========================================================================

    // addModule<T>()
    //
    // Creates and registers one module owned by this GameEngine.
    //
    // Eventually this likely does something conceptually like:
    //
    //     create unique_ptr<T>
    //     verify T is an IGameModule
    //     store ownership in modules_
    //     register type lookup in modulesByType_
    //     return reference to created T
    //
    //
    // IMPORTANT:
    //
    // Do NOT initialize the module here if you're using the staged startup:
    //
    //     register
    //       -> attach
    //       -> validate
    //       -> initialize
    //
    //
    // WHY TEMPLATE?
    //
    // So callers can eventually write:
    //
    //     addModule<sxFinanceModule>();
    //
    // and receive an actual sxFinanceModule& back.
    //
    //
    // C++ TIP:
    //
    // Template function implementations generally need to live in the header
    // because the compiler must see their definition when instantiating T.
    //
    // Don't move this implementation blindly into game_engine.cpp and then
    // wonder why the linker hates you.
    //
    template <typename T>
    T& addModule();


    // module<T>()
    //
    // Retrieves an already registered module BY TYPE.
    //
    // Example future use:
    //
    //     auto& finance = engine.module<sxFinanceModule>();
    //
    // The returned reference means:
    //
    //     - engine still owns it;
    //     - caller does not delete it;
    //     - caller receives direct typed access.
    //
    //
    // TODO:
    //
    // Decide failure behavior when T does not exist.
    //
    // Options later:
    //
    //     assert in programmer-error cases
    //     throw
    //     return pointer
    //
    // Don't overdesign this until first module registration works.
    //
    template <typename T>
    T& module();


    // hasModule<T>()
    //
    // Safe existence check before module<T>().
    //
    // Example:
    //
    //     if (engine.hasModule<sxFinanceModule>()) { ... }
    //
    template <typename T>
    bool hasModule() const;

protected:
    // Currently empty.
    //
    // GOOD.
    //
    // Don't put things here just because `protected` exists.
    //
    // Only use protected members if sxGameEngine is actually intended to have
    // subclasses that need internal access.
    //
    // At the moment, there is no strong reason to derive other engine classes
    // from sxGameEngine.
    //
    // You may eventually remove this section entirely.


private:
    // ========================================================================
    // Initialization stages
    // ========================================================================

    // registerModules()
    //
    // Defines the gameplay modules that exist in this SXFS build.
    //
    // Initial example:
    //
    //     Finance
    //
    // Later:
    //
    //     Finance
    //     Aircraft
    //     Inventory
    //     Market
    //     Operations
    //     Banking
    //     Facilities
    //
    //
    // Responsibility:
    //
    //     construct + register modules
    //
    // NOT:
    //
    //     database loading
    //     attaching engine
    //     initializing domain state
    //     simulation
    //
    //
    // QUESTION:
    //
    // Does this really need bool?
    //
    // If registration is hard-coded and failure means programmer error,
    // `void` may eventually be more honest.
    //
    // Keeping bool temporarily while the lifecycle is being built is fine.
    //
    bool registerModules();


    // attachModules()
    //
    // Connects every registered module back to THIS GameEngine instance.
    //
    // Conceptually:
    //
    //     for each module:
    //         module->attach(*this);
    //
    //
    // After this stage:
    //
    //     module.engine()
    //
    // becomes valid.
    //
    // Before this stage:
    //
    // modules must NOT assume they have an engine.
    //
    // Constructors should therefore remain boring.
    //
    bool attachModules();


    // validateModules()
    //
    // Validates ARCHITECTURE / REGISTRATION.
    //
    // Things that belong here:
    //
    //     - duplicate module types;
    //     - duplicate stable IDs;
    //     - missing required dependencies;
    //     - null module pointers;
    //     - module not attached correctly.
    //
    //
    // Things that DO NOT belong here:
    //
    //     - does player have enough cash;
    //     - is market stock sufficient;
    //     - is aircraft payload exceeded.
    //
    // Those are gameplay/domain validation responsibilities.
    //
    bool validateModules();


    // initializeModules()
    //
    // Tells the fully registered + attached + validated modules that the
    // GameEngine is now sufficiently alive for them to initialize.
    //
    // At this stage modules may safely:
    //
    //     - access engine();
    //     - read the bound SaveSession;
    //     - read current simulation time;
    //     - resolve declared module dependencies;
    //     - load module-specific projections/state if necessary.
    //
    //
    // A module initialization failure should fail GameEngine initialization.
    //
    bool initializeModules();


    // ========================================================================
    // Simulation internals
    // ========================================================================

    /*
    beginSimulationDay()

    Prepares processing of the CURRENT authoritative simulation day.

    Possible responsibilities later:

        - validate current simulation state;
        - mark simulation_day as processing;
        - prepare deterministic simulation context;
        - call module "day begin" hooks if we need them;
        - establish transaction context if advanceDay() doesn't own it.


    Do NOT increment the day yet.

    We are beginning processing OF the current day.
    */

    bool beginSimulationDay();


    /*
    simulateHour(hour)

    Core sub-step of daily simulation.

    GameEngine owns WHICH hour is being simulated.

    Modules own what their systems DO during that hour.

    Example later:

        GameEngine: "Simulate Day 7, Hour 13."

        WorldEvents: apply modifiers
        Facilities: produce/consume
        Markets: apply supply/demand and create candle
        Finance/Banking: process time obligations if relevant


    DO NOT let each module independently loop over its own 24-hour day.

    Otherwise every subsystem develops a different clock.
    */

    bool simulateHour(SimulationHour hour);


    /*
    completeSimulationDay()

    Finalizes the currently processed day AFTER every required hour has
    completed successfully.

    Possible later responsibilities:

        - run end-of-day hooks;
        - mark current simulation_day completed;
        - create/activate next simulation day;
        - update authoritative save metadata;
        - reset hour to 0;


    Important:

    Actual persistence must remain part of the SAME overall atomic operation
    as the day's simulation.

    Do not commit half-way through the day unless we explicitly redesign the
    simulation persistence model.

    */
    bool completeSimulationDay();


    // ========================================================================
    // Save/session ownership
    // ========================================================================

    /*
    _session

    GameEngine owns the active SaveSession.

    SaveSession already owns the lifetime of:

        world database
        save database

    GameEngine should not duplicate those database handles.

    When GameEngine dies, this unique_ptr destroys/releases the session.


    NAMING NOTE:

    You're currently mixing:

        _session
        modules_
        state_

    Pick ONE member naming convention.

    I strongly recommend trailing underscore:

        session_
        modules_
        modulesByType_
        state_
        simulationTime_

    It is standard-looking modern C++ and visually clean.
    */

    std::unique_ptr<SaveSession> _session;


    // ========================================================================
    // Module ownership
    // ========================================================================

    /*
    modules_

    OWNING collection.

    GameEngine exclusively owns every attached game module.

    unique_ptr means each module has one owner.

    vector means we can iterate all modules in a predictable collection.

    When modules_ is destroyed, all modules are destroyed automatically.

    */
    std::vector<
        std::unique_ptr<IGameModule>
    > _modules;


    /*
    modulesByType_

    NON-OWNING lookup index.

    This does NOT own modules.

    It merely points at objects whose lifetime is already owned by modules_.

    Example:

        typeid(sxFinanceModule)
                 |
                 v
            IGameModule*

    module<T>() can then locate a module quickly.


    IMPORTANT:

    Never delete pointers stored here.

    modules_ owns them.

    Also remember to keep this index consistent when modules_ changes.

    */
    std::unordered_map<
        std::type_index,
        IGameModule*> _modulesByType;


    // ========================================================================
    // Engine lifecycle state
    // ========================================================================

    /*
    state_

    Authoritative GameEngine lifecycle state.

    KEEP THIS PRIVATE.

    You previously also had:

        sxGameEngineState _state = ...

    in public.

    DO NOT KEEP BOTH.

    That creates two conflicting "truths" about engine state.

    There should be exactly one.

    */
    sxEngineStateEnum _state = sxEngineStateEnum::Empty;


    // ========================================================================
    // Simulation state
    // ========================================================================
    SimulationTime _simulationTime {};

    // ========================================================================
    // Possible later engine internals - DO NOT ADD YET
    // ========================================================================

    // FIXME SX remove this shit
    // Some things we have identified as likely future needs, but they should
    // only appear when the code actually requires them:
    //
    //     transaction coordinator
    //     pending command queue
    //     domain event queue
    //     simulation participant ordering
    //     simulation phases
    //     deterministic random/seed context
    //     SimConnect input adapter
    //
    // The fact that GameEngine will eventually orchestrate them does NOT mean
    // you need empty abstractions for all of them today.
};


#endif // SX_WORLD_SPHERE_WORKSPACE_GAMEENGINE_H
