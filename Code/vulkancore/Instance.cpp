#include "Instance.h"
#include <stdexcept>
#include <cstring>

namespace VKFW::vulkancore {

    // TODO L4.3: debugCallBack static function

    // TODO L4.3: CreateDebugUtilsMessengerEXT wrapper

    // TODO L4.3: DestroyDebugUtilsMessengerEXT wrapper

    void Instance::printAvailableExtensions() {
        uint32_t extensionCount = 0;
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
        std::vector<VkExtensionProperties> extensions(extensionCount);
        vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());

        std::cout << "Available extensions:" << std::endl;
        for (const auto& ext : extensions) {
            std::cout << " " << ext.extensionName << std::endl;
        }
    }

    std::vector<const char*> Instance::getRequiredExtensions() {
        uint32_t glfwExtCount = 0;
        const char** glfwExts = glfwGetRequiredInstanceExtensions(&glfwExtCount);

        std::vector<const char*> extensions(glfwExts, glfwExts + glfwExtCount);
        return extensions;
    }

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

        auto extensions = getRequiredExtensions();
        VkInstanceCreateInfo ci{};
        ci.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        ci.pApplicationInfo = &appInfo;
        ci.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
        ci.ppEnabledExtensionNames = extensions.data();

        if (vkCreateInstance(&ci, nullptr, &mInstance) != VK_SUCCESS) {
            throw std::runtime_error("Error: failed to create instance");
        }

        // TODO L4.3: setupDebugger call
    }

    Instance::~Instance() {
        // TODO L4.3: destroy debug messenger
        vkDestroyInstance(mInstance, nullptr);
    }

}