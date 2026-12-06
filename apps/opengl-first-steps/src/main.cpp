#include <GLFW/glfw3.h>

#include <cstdlib>
#include <iostream>

int main()
{
    if (glfwInit() == GLFW_FALSE) {
        std::cerr << "Could not initialize GLFW.\n";
        return EXIT_FAILURE;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        1280, 720, "SX OpenGL First Steps", nullptr, nullptr);

    if (window == nullptr) {
        std::cerr << "Could not create the GLFW window.\n";
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);

    while (glfwWindowShouldClose(window) == GLFW_FALSE) {
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
