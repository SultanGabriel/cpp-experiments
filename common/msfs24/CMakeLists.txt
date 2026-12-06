add_library(sx_msfs24 STATIC
    msfs24_connection.cpp
    msfs24_connection.h
    msfs24_logging_categories.cpp
    msfs24_logging_categories.h
    msfs24_simvar_catalog.cpp
    msfs24_simvar_catalog.h
    msfs24_telemetry.cpp
    msfs24_telemetry.h
    msfs24_types.h
)

target_include_directories(sx_msfs24 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/..")
target_link_libraries(sx_msfs24 PUBLIC Qt6::Core)

if (SX_ENABLE_MSFS24_SIMCONNECT)
    target_compile_definitions(sx_msfs24 PRIVATE SX_ENABLE_MSFS24_SIMCONNECT=1)
    target_include_directories(sx_msfs24 PRIVATE "${MSFS24_SDK_ROOT}/SimConnect SDK/include")
    target_link_libraries(sx_msfs24 PRIVATE
        "${MSFS24_SDK_ROOT}/SimConnect SDK/lib/SimConnect.lib"
        shlwapi
        user32
        ws2_32
    )
endif()
