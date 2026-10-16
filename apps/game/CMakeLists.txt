add_executable(sx_game
    src/game_main.cpp
    src/models/new_save_draft.h
    src/ui/app/game_window.cpp
    src/ui/app/game_window.h
    src/ui/screens/main_menu_screen.cpp
    src/ui/screens/main_menu_screen.h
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
    src/save/save_types.h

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

add_custom_command(TARGET sx_game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/data/sx-world.db"
        "$<TARGET_FILE_DIR:sx_game>/sx-world.db"
)
