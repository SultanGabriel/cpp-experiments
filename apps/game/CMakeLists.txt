add_executable(sx_game
    src/game_main.cpp
    src/game_logging_categories.cpp
    src/game_logging_categories.h
    src/models/new_save_draft.h
    src/ui/app/game_window.cpp
    src/ui/app/game_window.h
    src/ui/screens/main_menu_screen.cpp
    src/ui/screens/main_menu_screen.h
    src/ui/screens/dashboard/dashboard_area_page.cpp
    src/ui/screens/dashboard/dashboard_area_page.h
    src/ui/screens/dashboard/dashboard_module_page.cpp
    src/ui/screens/dashboard/dashboard_module_page.h
    src/ui/screens/dashboard/dashboard_screen.cpp
    src/ui/screens/dashboard/dashboard_screen.h
    src/ui/screens/dashboard/finance/finance_overview_page.cpp
    src/ui/screens/dashboard/finance/finance_overview_page.h
    src/ui/screens/dashboard/finance/finance_transactions_page.cpp
    src/ui/screens/dashboard/finance/finance_transactions_page.h
    src/ui/screens/dashboard/finance/finance_loans_page.cpp
    src/ui/screens/dashboard/finance/finance_loans_page.h
    src/ui/screens/dashboard/markets/goods_market_page.cpp
    src/ui/screens/dashboard/markets/goods_market_page.h
    src/ui/screens/save_creation/save_creation_flow.cpp
    src/ui/screens/save_creation/save_creation_flow.h
    src/ui/components/airport_selector.cpp
    src/ui/components/airport_selector.h
    src/ui/components/player_profile_editor.cpp
    src/ui/components/player_profile_editor.h
    src/ui/components/company_profile_editor.cpp
    src/ui/components/company_profile_editor.h
    src/world/world_database.cpp
    src/world/world_database.h
    src/world/world_repository.cpp
    src/world/world_repository.h
    src/world/world_types.h
    src/save/save_database.cpp
    src/save/save_database.h
    src/save/save_repository.cpp
    src/save/save_repository.h
    src/save/save_session.cpp
    src/save/save_session.h
    src/save/save_types.h

    "${CMAKE_CURRENT_LIST_DIR}/theme/game.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/qdarkstyle/darkstyle.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/application.qrc"
        src/engine/game_engine.cpp
        src/engine/game_engine.h
        src/engine/IGameModule.h
        src/engine/engine_definitions.h
        src/application/GameController.h
        src/application/game_controller.cpp
        src/application/game_controller.h

)

set_target_properties(sx_game PROPERTIES
    OUTPUT_NAME game
)

target_include_directories(sx_game
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(sx_game
    PRIVATE
        sx_common
)

add_custom_command(TARGET sx_game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/data/sx-world.db"
        "$<TARGET_FILE_DIR:sx_game>/sx-world.db"
)
