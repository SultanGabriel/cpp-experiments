# Copy this directory to apps/<new-app> and rename the target before enabling it
# from the workspace root.

add_executable(sx_app_template
    src/app_main.cpp
    src/ui/app/main_window.cpp
    src/ui/app/main_window.h
    src/ui/screens/home_screen.cpp
    src/ui/screens/home_screen.h

    theme/app.qrc
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/qdarkstyle/darkstyle.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/application.qrc"
)

set_target_properties(sx_app_template PROPERTIES
    OUTPUT_NAME app-template
)

target_include_directories(sx_app_template
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(sx_app_template
    PRIVATE
        sx_common
)
