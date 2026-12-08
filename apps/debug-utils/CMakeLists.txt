find_package(Qt6 REQUIRED COMPONENTS OpenGL OpenGLWidgets)

add_executable(sx_debug_utils
    src/sx-world-sphere.cpp
    src/sx-world-sphere.h
    src/debug_logging_categories.cpp
    src/debug_logging_categories.h
    src/window_main.cpp
    src/window_main.h

    src/render/earth_renderer.cpp
    src/render/earth_renderer.h
    src/render/globe_camera.cpp
    src/render/globe_camera.h
    src/render/globeview.cpp
    src/render/globeview.h
    src/render/overlay_feature_mapper.cpp
    src/render/overlay_feature_mapper.h
    src/render/overlay_renderer.cpp
    src/render/overlay_renderer.h
    src/render/overlay_types.h
    src/render/render_context.h
    src/render/sx-textures.cpp
    src/render/sx-textures.h

    src/ui/debug_controls_dock.cpp
    src/ui/debug_controls_dock.h
    src/ui/feature_details_dock.cpp
    src/ui/feature_details_dock.h
    src/ui/flight_plan_dock.cpp
    src/ui/flight_plan_dock.h
    src/ui/msfs24_connection_dock.cpp
    src/ui/msfs24_connection_dock.h
    src/ui/msfs24_aircraft_state_explorer.cpp
    src/ui/msfs24_aircraft_state_explorer.h
    src/ui/aircraft_state_model.cpp
    src/ui/aircraft_state_model.h
    src/ui/search_dock.cpp
    src/ui/search_dock.h
    src/ui/app/main_menu_screen.cpp
    src/ui/app/main_menu_screen.h
    src/ui/app/world_builder/world_builder_commodities_panel.cpp
    src/ui/app/world_builder/world_builder_commodities_panel.h
    src/ui/app/world_builder/world_builder_import_list_panel.cpp
    src/ui/app/world_builder/world_builder_import_list_panel.h
    src/ui/app/world_builder/world_builder_market_profiles_panel.cpp
    src/ui/app/world_builder/world_builder_market_profiles_panel.h
    src/ui/app/world_builder/world_builder_recipes_panel.cpp
    src/ui/app/world_builder/world_builder_recipes_panel.h
    src/ui/app/world_builder/world_builder_screen.cpp
    src/ui/app/world_builder/world_builder_screen.h
    src/ui/app/world_builder/world_builder_state.h
    src/ui/screens/debug/debug_screen.cpp
    src/ui/screens/debug/debug_screen.h
    src/ui/screens/start/start_screen.cpp
    src/ui/screens/start/start_screen.h
    src/ui/screens/templates/template_page.cpp
    src/ui/screens/templates/template_page.h
    src/ui/screens/templates/templates_screen.cpp
    src/ui/screens/templates/templates_screen.h
    src/ui/screens/templates/pages/dashboard_page.cpp
    src/ui/screens/templates/pages/dashboard_page.h
    src/ui/screens/templates/pages/data_gallery_page.cpp
    src/ui/screens/templates/pages/data_gallery_page.h
    src/ui/screens/templates/pages/empty_workspace_page.cpp
    src/ui/screens/templates/pages/empty_workspace_page.h
    src/ui/screens/templates/pages/flight_plan_page.cpp
    src/ui/screens/templates/pages/flight_plan_page.h
    src/ui/screens/templates/pages/map_workspace_page.cpp
    src/ui/screens/templates/pages/map_workspace_page.h
    src/ui/screens/templates/pages/panel_lab_page.cpp
    src/ui/screens/templates/pages/panel_lab_page.h
    src/ui/screens/templates/pages/player_company_creation_page.cpp
    src/ui/screens/templates/pages/player_company_creation_page.h
    src/ui/screens/templates/pages/search_details_page.cpp
    src/ui/screens/templates/pages/search_details_page.h
    src/ui/screens/templates/pages/settings_page.cpp
    src/ui/screens/templates/pages/settings_page.h

    src/database/airport_repository.cpp
    src/database/airport_repository.h
    src/database/airport_context_resolver.cpp
    src/database/airport_context_resolver.h
    src/database/lnm_database.cpp
    src/database/lnm_database.h
    src/database/overlay_data_service.cpp
    src/database/overlay_data_service.h
    src/database/world_builder_service.cpp
    src/database/world_builder_service.h
    src/db/nav_repository.cpp
    src/db/nav_repository.h
    src/db/runway_repository.cpp
    src/db/runway_repository.h
    src/render/tile_debug_renderer.cpp
    src/render/tile_debug_renderer.h
    src/render/tile_types.h

    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/qdarkstyle/darkstyle.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/application.qrc"
        src/render/tile_selector.cpp
)

set_target_properties(sx_debug_utils PROPERTIES
    OUTPUT_NAME debug-utils
)

target_include_directories(sx_debug_utils
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(sx_debug_utils
    PRIVATE
        sx_common
        sx_msfs24
        Qt6::OpenGL
        Qt6::OpenGLWidgets
)

add_custom_command(TARGET sx_debug_utils POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/data/textures"
        "$<TARGET_FILE_DIR:sx_debug_utils>/textures"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:sx_debug_utils>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/data/little_navmap_msfs24.sqlite"
        "$<TARGET_FILE_DIR:sx_debug_utils>/little_navmap_msfs24.sqlite"
)

if (SX_ENABLE_MSFS24_SIMCONNECT)
    add_custom_command(TARGET sx_debug_utils POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MSFS24_SDK_ROOT}/SimConnect SDK/lib/SimConnect.dll"
            "$<TARGET_FILE_DIR:sx_debug_utils>/SimConnect.dll"
    )
endif()
