# CMakeList.txt : CMake project for sx-world-sphere, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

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

  "db/lnm_database.cpp"
  "db/lnm_database.h"
  "db/airport_repository.cpp"
  "db/airport_repository.h"

  "db/overlay_data_service.h"
  "db/overlay_data_service.cpp"

  "domain/airport.h"
  "domain/nav_features.h"
  "domain/runway.h"

  "theme/qdarkstyle/darkstyle.qrc"
   "render/overlay_types.h")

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

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Sql 3DCore 3DRender 3DInput 3DExtras )

target_link_libraries(sx-world-sphere
    Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql
    Qt5::3DCore Qt5::3DExtras
    Qt5::3DInput Qt5::3DRender
)
