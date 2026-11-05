add_executable(sx_dashboard
    src/app_main.cpp
    src/ui/app/dashboard_window.cpp
    src/ui/app/dashboard_window.h
    src/ui/screens/dashboard_home_screen.cpp
    src/ui/screens/dashboard_home_screen.h

    theme/dashboard.qrc
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/qdarkstyle/darkstyle.qrc"
    "${CMAKE_CURRENT_LIST_DIR}/../../common/theme/application.qrc"
)

set_target_properties(sx_dashboard PROPERTIES
    OUTPUT_NAME sx-dashboard
)

target_include_directories(sx_dashboard
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(sx_dashboard
    PRIVATE
        sx_common
)
