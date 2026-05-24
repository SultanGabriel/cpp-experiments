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
add_executable (sx-world-sphere "sx-world-sphere.cpp" "sx-world-sphere.h" "window_main.cpp" "window_main.h" "widget_globe.h" "widget_globe.cpp" "globeview.h" "globeview.cpp" "sx-textures.h" "sx-textures.cpp" "globe_camera.h" "globe_camera.cpp" "earth_renderer.cpp" "earth_renderer.h" "render_context.h")

# Copy textures folder next to the built executable
add_custom_command(TARGET sx-world-sphere POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/data/textures"
        "$<TARGET_FILE_DIR:sx-world-sphere>/textures"
)

file(COPY shaders DESTINATION ${CMAKE_BINARY_DIR})

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET sx-world-sphere PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets 3DCore 3DRender 3DInput 3DExtras)

target_link_libraries(sx-world-sphere
    Qt5::Core Qt5::Gui Qt5::Widgets
    Qt5::3DCore Qt5::3DExtras
    Qt5::3DInput Qt5::3DRender
)
