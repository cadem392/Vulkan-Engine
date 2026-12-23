#pragma once

#include <cstdint>
#include <string>

struct GLFWwindow;

namespace vke {
    
    struct WindowConfig {
        std::string title = "Vulkan Engine";
        uint32_t width = 1280;
        uint32_t height = 720;
        bool resizable = true;
    };

    class Window {
        public:
            explicit Window(const WindowConfig& config = {});
            ~Window();

            Window(const Window&) = delete;
            Window& operator=(const Window&) = delete;

            Window(Window&&) = delete;
            Window& operator=(Window&&) = delete;

            bool shouldClose() const;
            void pollEvents() const;

            uint32_t framebufferWidth() const;
            uint32_t framebufferHeight() const;

            bool wasResized();

            GLFWwindow* handle() const { return m_window; }

        private:
            static void framebufferResizeCallback(GLFWwindow* window, int width, int height);

            GLFWwindow* m_window = nullptr;
            bool m_resized = false;
    };
}