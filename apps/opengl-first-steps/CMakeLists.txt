find_package(glfw3 REQUIRED)

add_executable(sx_opengl_first_steps
    src/main.cpp
)

target_link_libraries(sx_opengl_first_steps
    PRIVATE
        glfw
)

# This GLFW-only target does not use Qt generated sources.
set_target_properties(sx_opengl_first_steps PROPERTIES
        OUTPUT_NAME sx_opengl_first
        AUTOMOC OFF
        AUTOUIC OFF
        AUTORCC OFF
)

set_target_properties(sx_opengl_first_steps PROPERTIES
    OUTPUT_NAME sx_opengl_first
)
