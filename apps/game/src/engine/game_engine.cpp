//
// Created by sulta on 16/10/2026.
//

#include "game_engine.h"

#include "../game_logging_categories.h"

#include <logging/logging_categories.h>
#include "engine/engine_definitions.h"


sxGameEngine::sxGameEngine()
{
    // FIXME this throws error here ?
    // Empty for now
}

bool sxGameEngine::initialize(std::unique_ptr<SaveSession> session)
{
    qCInfo(sxGameEngineCore) << "Initialising Game Engine";

    // WATCH OUT:
    // If your CLASS is also called sxGameEngine, your logging category should
    // probably NOT also be called sxGameEngine.
    //
    // Give the logging category a distinct name such as gameEngineLog or
    // something similar. Otherwise you're making C++ identifier resolution
    // unnecessarily cursed.

    _state = sxEngineStateEnum::Initializing;


    //attachSession(...);

    // GOOD that you already mentally separated this.
    //
    // attachSession should ONLY establish ownership of the active SaveSession.
    //
    // It should not:
    // - initialize Finance
    // - simulate anything
    // - create modules
    // - start changing the save
    //
    // One job:
    //
    // GameEngine now owns/uses this game session.


    // loadCoreState();

    // Also good separation.
    //
    // This should load ENGINE-OWNED state, not module state.
    //
    // Examples:
    // - current simulation day
    // - current simulation hour
    // - world seed / save seed if the engine needs them
    //
    // Finance-specific state should be loaded by Finance.
    // Market-specific state should be loaded by Market.
    //
    // Otherwise GameEngine really WILL become a garbage god object.


    registerModules();

    // This should answer:
    //
    // "Which gameplay modules exist in this build of SXFS?"
    //
    // Example eventually:
    //
    // Finance
    // Aircraft
    // Inventory
    // Market
    //
    // IMPORTANT:
    // Registration should NOT initialize the modules.
    //
    // At this point you're only constructing/owning them and putting them
    // into the module registry.


    attachModules();

    // Now every module receives a non-owning reference back to *this* engine.
    //
    // After this step:
    //
    //     FinanceModule -> engine()
    //
    // becomes possible.
    //
    // Before this step, modules MUST NOT try to access the GameEngine.
    //
    // This is why module constructors should remain boring.


    validateModules();

    // This is the stage where you catch architectural stupidity EARLY.
    //
    // Validate things such as:
    //
    // - null modules
    // - duplicate module IDs
    // - duplicate module types
    // - required dependencies missing
    // - modules not attached
    //
    // Example later:
    //
    // Market requires Inventory
    //
    // If Inventory isn't registered:
    //
    // STOP initialization here.
    //
    // Do not discover that 40 minutes later when the player clicks Buy.


    initializeModules();

    // NOW modules are allowed to actually initialize themselves.
    //
    // At this point:
    //
    // - SaveSession exists
    // - engine core state exists
    // - every module exists
    // - every module knows its GameEngine
    // - dependencies have been validated
    //
    // Finance can now safely read its account state, for example.
    //
    // Market can later safely discover Finance/Inventory, etc.


    return true;

    // BIGGEST CURRENT DESIGN BUG:
    //
    // You're calling several bool-ish stages and blindly returning true.
    //
    // If:
    //
    //     validateModules()
    //
    // fails, initialize() MUST NOT continue into initializeModules().
    //
    // Each initialization stage needs failure propagation.
    //
    // Conceptually:
    //
    //     stage fails
    //          ↓
    //     log useful error
    //          ↓
    //     state = Failed
    //          ↓
    //     return false
    //
    // Don't implement fancy exception machinery yet.
    // Boring bool propagation is perfectly fine here.
}


bool sxGameEngine::registerModules()
{
    qCInfo(sxGameEngineCore) << "registering modules...";

    // This currently does nothing, which is fine while you're creating the
    // skeleton.
    //
    // Its future responsibility is ONLY:
    //
    //     create modules
    //     put them under GameEngine ownership
    //     register them for lookup
    //
    // Do not attach them here.
    // Do not initialize them here.
    // Do not touch the DB here.
    //
    //
    // Think:
    //
    // modules_
    //
    //     FinanceModule
    //     DebugModule
    //
    //
    // TIP:
    // Start with Finance + one absolutely stupid test module.
    //
    // If two modules can:
    // - register
    // - attach
    // - initialize
    // - access the same GameEngine
    //
    // then your module architecture actually works.


    return true;
}


bool sxGameEngine::attachModules()
{
    qCInfo(sxGameEngineCore) << "attaching modules...";
    // This should eventually be almost boring.
    //
    // Conceptually:
    //
    // for each registered module:
    //     module.attach(*this)
    //
    //
    // That's basically it.
    //
    // If attachModules becomes 300 lines long, something has gone wrong.
    //
    //
    // IMPORTANT OWNERSHIP RULE:
    //
    // GameEngine OWNS modules.
    //
    // Modules only HOLD A NON-OWNING REFERENCE/POINTER to GameEngine.
    //
    //
    //     GameEngine ──owns──> FinanceModule
    //         ▲                    │
    //         └──non-owning────────┘
    //
    //
    // Do not use shared_ptr in both directions.
    // You do not need that hell.


    return true;
}


bool sxGameEngine::validateModules()
{
    qCInfo(sxGameEngineCore) << "validating modules...";
    // This function is going to become surprisingly valuable.
    //
    // DON'T validate gameplay here.
    //
    // This is architectural/runtime configuration validation.
    //
    // Things that belong here:
    //
    // [ ] every module pointer is valid
    // [ ] module IDs are unique
    // [ ] module types are unique
    // [ ] every module is attached
    // [ ] declared dependencies exist
    // [ ] maybe simulation phases are valid later
    //
    //
    // Things that DO NOT belong here:
    //
    // [x] player has enough money
    // [x] aircraft has enough capacity
    // [x] medicine stock is sufficient
    //
    // Those belong to the modules themselves.


    return true;
}


// MISSING:
// You call initializeModules() above, so make sure it actually exists in your
// class declaration and implementation.
//
// Keep its responsibility narrow:
//
//     tell each already-attached, already-validated module:
//         "you may now initialize yourself"
//
// Nothing more.
//
//
//
// ALSO MISSING CONCEPTUALLY:
// shutdown().
//
// You don't necessarily have to implement it right now, but start thinking
// symmetrically:
//
// initialize:
//
//     attach session
//     load engine state
//     register modules
//     attach modules
//     validate modules
//     initialize modules
//
// shutdown:
//
//     stop simulation
//     let modules finish if required
//     destroy modules
//     release session
//
// Destruction may eventually do most of this automatically through RAII.
// Don't manually invent cleanup work that unique_ptr already does.


// =======================================

SimulationDay sxGameEngine::currentDay() const
{
    return _simulationTime.day;
}



// =======================================
bool sxGameEngine::beginSimulationDay()
{

    // FIXME SX : Implement beginSimulationDay

    return true;
}

bool sxGameEngine::completeSimulationDay()
{

    // FIXME SX : Implement completeSimulationDay

    return true;
}

bool sxGameEngine::simulateHour(SimulationHour hour)
{

    // FIXME SX : Implement simulateHour

    return true;
}
