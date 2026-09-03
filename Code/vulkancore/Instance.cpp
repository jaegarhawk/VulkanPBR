#include "Instance.h"
#include <stdexcept>
#include <cstring>

namespace VKFW::vulkancore {

    // TODO L4.3: debugCallBack static function

    // TODO L4.3: CreateDebugUtilsMessengerEXT wrapper

    // TODO L4.3: DestroyDebugUtilsMessengerEXT wrapper

    // TODO L4.2: printAvailableExtensions implementation

    // TODO L4.2: getRequiredExtensions implementation

    // TODO L4.3: checkValidationLayerSupport implementation

    // TODO L4.3: setupDebugger implementation

    Instance::Instance(bool enableValidationLayer)
        : mEnableValidationLayer(enableValidationLayer)
    {
        // TODO L4.3: validation layer check

        // TODO L4.2: version check, appInfo, createInfo, vkCreateInstance
        uint32_t supportedVersion = VK_API_VERSION_1_0;
        vkEnumerateInstanceVersion(&supportedVersion);
        if (supportedVersion < VK_API_VERSION_1_4) {
            throw std::runtime_error("Error: Vulkan 1.4 not supported on this system");
        }

        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "vulkanframework";
        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "NO ENGINE";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_4;

        VkInstanceCreateInfo ci{};
        ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        ci.pApplicationInfo = &appInfo;
        ci.enabledExtensionCount = 

        // TODO L4.3: setupDebugger call
    }

    Instance::~Instance() {
        // TODO L4.3: destroy debug messenger
        vkDestroyInstance(mInstance, nullptr);
    }

}