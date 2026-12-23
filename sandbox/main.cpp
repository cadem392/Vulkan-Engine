#include <cstdio>
#include <exception>

#include "vke/window.hpp"

int main() {
    try {
        vke::Window window({
            .title = "Vulkan Engine",
            .width = 1280,
            .height = 720,
            .resizable = true
        });

        while (!window.shouldClose()) {
            window.pollEvents();

            if (window.wasResized()) {
                std::printf("Window resized to %ux%u\n", 
                    window.framebufferWidth(), 
                    window.framebufferHeight());
            }
        }

    } catch (const std::exception& e) {
        std::fprintf(stderr, "Fatal: %s\n", e.what());
        return 1;
    }

    return 0;
}
