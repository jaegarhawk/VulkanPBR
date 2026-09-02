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

        // TODO L4.3: setupDebugger call
    }

    Instance::~Instance() {
        // TODO L4.3: destroy debug messenger
        vkDestroyInstance(mInstance, nullptr);
    }

}