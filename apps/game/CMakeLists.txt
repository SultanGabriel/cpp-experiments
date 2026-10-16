add_executable(sx_game
    src/game_main.cpp
    src/app/game_window.cpp
    src/app/game_window.h
    src/screens/main_menu_screen.cpp
    src/screens/main_menu_screen.h
    src/save_creation/new_save_draft.h
    src/save_creation/save_creation_flow.cpp
    src/save_creation/save_creation_flow.h
    src/profiles/player_profile_editor.cpp
    src/profiles/player_profile_editor.h
    src/profiles/company_profile_editor.cpp
    src/profiles/company_profile_editor.h
    src/world/world_catalog.cpp
    src/world/world_catalog.h
    src/world/airport_selector.cpp
    src/world/airport_selector.h

    "${CMAKE_CURRENT_LIST_DIR}/theme/game.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/qdarkstyle/darkstyle.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/application.qrc"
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
