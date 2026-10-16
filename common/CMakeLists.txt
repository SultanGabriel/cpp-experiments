find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

add_library(sx_common STATIC
    database/sqlite_database.cpp
    database/sqlite_database.h
    domain/airport.h
    domain/nav_features.h
    domain/runway.h
    ui/components/candlestick_chart.cpp
    ui/components/candlestick_chart.h
    ui/components/navigation_card.cpp
    ui/components/navigation_card.h
    ui/components/pane_workspace.cpp
    ui/components/pane_workspace.h
    ui/components/volume_chart.cpp
    ui/components/volume_chart.h
    ui/components/widget_helpers.cpp
    ui/components/widget_helpers.h
)

target_include_directories(sx_common
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(sx_common
    PUBLIC
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Sql
)
