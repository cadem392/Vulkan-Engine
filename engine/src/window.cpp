#include "vke/window.hpp"

#include <GLFW/glfw3.h>

#include <stdexcept>

namespace vke {

    Window::Window(const WindowConfig& config) {
        if (!glfwInit()) {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, config.resizable ? GLFW_TRUE : GLFW_FALSE);

        m_window = glfwCreateWindow(
            static_cast<int>(config.width),
            static_cast<int>(config.height),
            config.title.c_str(),
            nullptr,
            nullptr);
        
        if (!m_window) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        glfwSetWindowUserPointer(m_window, this);
        glfwSetFramebufferSizeCallback(m_window, framebufferResizeCallback);
    }

    Window::~Window() {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    bool Window::shouldClose() const {
        return glfwWindowShouldClose(m_window); 
    }

    void Window::pollEvents() const {
        glfwPollEvents();
    }

    uint32_t Window::framebufferWidth() const {
        int width, height;
        glfwGetFramebufferSize(m_window, &width, &height);
        return static_cast<uint32_t>(width);
    }

    uint32_t Window::framebufferHeight() const {
        int width, height;
        glfwGetFramebufferSize(m_window, &width, &height);
        return static_cast<uint32_t>(height);
    }

    bool Window::wasResized() {
        bool resized = m_resized;
        m_resized = false;
        return resized;
    } 

    void Window::framebufferResizeCallback(GLFWwindow* window, int /*width*/, int /*height*/) {
            auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
            self->m_resized = true;
        }

    namespace {

        
    }
}