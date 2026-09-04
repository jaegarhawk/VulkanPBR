#pragma once
#include "vk_common.h"

namespace VKFW::vulkancore {

    class Instance {
    public:
        explicit Instance(bool enableValidationLayer = true);
        ~Instance();

        VkInstance getInstance() const { return mInstance; }

    private:
        // TODO L4.3: setupDebugger()
        // TODO L4.3: checkValidationLayerSupport()
        std::vector<const char*> getRequiredExtensions();
        void printAvailableExtensions();

        // TODO L4.1: private members (mInstance, mDebugger, mEnableValidationLayer)
        VkInstance mInstance{ VK_NULL_HANDLE };
        VkDebugUtilsMessengerEXT mDebugger{ VK_NULL_HANDLE };
        bool mEnableValidationLayer{ true };

        const std::vector<const char*> validationLayers = {
            "VK_LAYER_KHRONOS_validation"
        };
    };

}