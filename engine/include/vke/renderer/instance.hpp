#pragma once

#include <vulkan/vulkan.h>

#include <string>

namespace vke {
    struct InstanceConfig {
        std::string appName = "Vulkan Engine App";
        bool enableValidationLayers = true;
    };

    class Instance {
        public:
            explicit Instance(const InstanceConfig& config = {});
            ~Instance();

            Instance(const Instance&) = delete;
            Instance& operator=(const Instance&) = delete;
            Instance(Instance&&) = delete;
            Instance& operator=(Instance&&) = delete;

            VkInstance handle() const { return m_instance; }

        private:
            static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
                VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                VkDebugUtilsMessageTypeFlagsEXT messageType,
                const VkDebugUtilsMessengerCallbackDataEXT* data,
                void* userData);

            VkInstance m_instance = VK_NULL_HANDLE;
            VkDebugUtilsMessengerEXT m_debugMessenger = VK_NULL_HANDLE;
    };
}