# CMakeList.txt : CMake project for sx-world-sphere, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.21)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("sx-world-sphere")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Add source to this project's executable.
add_executable (sx-world-sphere 
  "sx-world-sphere.cpp" 
  "sx-world-sphere.h" 

  "window_main.cpp" 
  "window_main.h"   

  "render/globeview.h" 
  "render/globeview.cpp" 
  "render/sx-textures.h" 
  "render/sx-textures.cpp" 
  "render/globe_camera.h" 
  "render/globe_camera.cpp" 
  "render/earth_renderer.cpp" 
  "render/earth_renderer.h" 
  "render/render_context.h" 
  "render/overlay_feature_mapper.h" 
  "render/overlay_feature_mapper.cpp"
  "render/overlay_renderer.cpp"
  "render/overlay_renderer.h"

  "ui/flight_plan_dock.h"
  "ui/flight_plan_dock.cpp"
  "ui/debug_controls_dock.h"
  "ui/debug_controls_dock.cpp"
  "ui/search_dock.h"
  "ui/search_dock.cpp"
  "ui/feature_details_dock.h"
  "ui/feature_details_dock.cpp"

  "ui/components/navigation_card.h"
  "ui/components/navigation_card.cpp"
  "ui/components/candlestick_chart.h"
  "ui/components/candlestick_chart.cpp"
  "ui/components/volume_chart.h"
  "ui/components/volume_chart.cpp"
  "ui/components/pane_workspace.h"
  "ui/components/pane_workspace.cpp"
  "ui/components/widget_helpers.h"
  "ui/components/widget_helpers.cpp"

  "ui/app/main_menu_screen.h"
  "ui/app/main_menu_screen.cpp"

  "ui/screens/start/start_screen.h"
  "ui/screens/start/start_screen.cpp"
  "ui/screens/templates/templates_screen.h"
  "ui/screens/templates/templates_screen.cpp"
  "ui/screens/templates/template_page.h"
  "ui/screens/templates/template_page.cpp"
  "ui/screens/templates/pages/empty_workspace_page.h"
  "ui/screens/templates/pages/empty_workspace_page.cpp"
  "ui/screens/templates/pages/search_details_page.h"
  "ui/screens/templates/pages/search_details_page.cpp"
  "ui/screens/templates/pages/map_workspace_page.h"
  "ui/screens/templates/pages/map_workspace_page.cpp"
  "ui/screens/templates/pages/flight_plan_page.h"
  "ui/screens/templates/pages/flight_plan_page.cpp"
  "ui/screens/templates/pages/dashboard_page.h"
  "ui/screens/templates/pages/dashboard_page.cpp"
  "ui/screens/templates/pages/settings_page.h"
  "ui/screens/templates/pages/settings_page.cpp"
  "ui/screens/templates/pages/panel_lab_page.h"
  "ui/screens/templates/pages/panel_lab_page.cpp"
  "ui/screens/templates/pages/data_gallery_page.h"
  "ui/screens/templates/pages/data_gallery_page.cpp"
  "ui/screens/templates/pages/player_company_creation_page.h"
  "ui/screens/templates/pages/player_company_creation_page.cpp"
  "ui/app/world_builder/world_builder_screen.h"
  "ui/app/world_builder/world_builder_screen.cpp"
  "ui/app/world_builder/world_builder_import_list_panel.h"
  "ui/app/world_builder/world_builder_import_list_panel.cpp"
  "ui/app/world_builder/world_builder_commodities_panel.h"
  "ui/app/world_builder/world_builder_commodities_panel.cpp"
  "ui/app/world_builder/world_builder_market_profiles_panel.h"
  "ui/app/world_builder/world_builder_market_profiles_panel.cpp"
  "ui/app/world_builder/world_builder_recipes_panel.h"
  "ui/app/world_builder/world_builder_recipes_panel.cpp"
  "ui/app/world_builder/world_builder_state.h"
  "ui/screens/debug/debug_screen.h"
  "ui/screens/debug/debug_screen.cpp"

  "database/sqlite_database.cpp"
  "database/sqlite_database.h"
  "database/lnm_database.cpp"
  "database/lnm_database.h"
  "database/airport_repository.cpp"
  "database/airport_repository.h"
  "database/world_builder_service.cpp"
  "database/world_builder_service.h"
  "database/overlay_data_service.h"
  "database/overlay_data_service.cpp"

  "domain/airport.h"
  "domain/nav_features.h"
  "domain/runway.h"

  "theme/qdarkstyle/darkstyle.qrc"
  "theme/application.qrc"
   "render/overlay_types.h")

target_include_directories(sx-world-sphere PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Copy textures folder next to the built executable
add_custom_command(TARGET sx-world-sphere POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/data/textures"
        "$<TARGET_FILE_DIR:sx-world-sphere>/textures"
)

file(COPY shaders DESTINATION ${CMAKE_BINARY_DIR})
file(COPY data/little_navmap_msfs24.sqlite DESTINATION ${CMAKE_BINARY_DIR})



if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET sx-world-sphere PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.

find_package(Qt6 REQUIRED COMPONENTS
  Core
  Gui
  Widgets
  Sql
  OpenGL
  OpenGLWidgets
)

target_link_libraries(sx-world-sphere
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)
