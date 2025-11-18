#include "ErrorToast.h"
#ifdef _WIN32
#include <Windows.h>
#else
#include <GLFW/glfw3.h>
#endif
void ErrorToast::ShowGLFWToast(const std::string& message,unsigned const int width, unsigned const int height, int durationMs)
{
    std::thread([width, height, message, durationMs]() {
#ifdef _WIN32
        MessageBoxA(nullptr, message.c_str(), "Error Neural Vextra", MB_OK | MB_ICONERROR);
#else
        if (!glfwInit()) {
            std::cerr << "[ErrorToast] Failed to initialize GLFW.\n";
            return;
        }

        glfwWindowHint(GLFW_DECORATED, GLFW_TRUE);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);
        glfwWindowHint(GLFW_FOCUS_ON_SHOW, GLFW_TRUE);
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        GLFWwindow* toast = glfwCreateWindow(width, height, message.c_str(), nullptr, nullptr);
        if (!toast) {
            glfwTerminate();
            std::cerr << "[ErrorToast] Failed to create toast window.\n";
            return;
        }

        // Center window
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);
        int screenWidth = mode ? mode->width : 1920;
        int screenHeight = mode ? mode->height : 1080;
        glfwSetWindowPos(toast, (screenWidth - width) / 2, (screenHeight - height) / 2);

        auto start = std::chrono::high_resolution_clock::now();
        while (!glfwWindowShouldClose(toast))
        {
            glfwPollEvents();
            auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::high_resolution_clock::now() - start).count();
            if (elapsed > durationMs)
                glfwSetWindowShouldClose(toast, GLFW_TRUE);
        }

        glfwDestroyWindow(toast);
        glfwTerminate();
#endif
        }).detach();
}
