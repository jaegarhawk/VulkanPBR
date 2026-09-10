#include "device.h"


namespace VKFW::vulkancore {

    Device::Device(Ref<Instance> instance, Ref<WindowSurface> surface)
        : mInstance(instance), mSurface(surface)
    {
        pickPhysicalDevice();
        initQueueFamilies(mPhysicalDevice);
        createLogicalDevice();
    }

    Device::~Device() {
        vkDestroyDevice(mDevice, nullptr);
    }

    // ---------------------------------------------------------------
    // Score a physical device. Returns 0 if unsuitable (missing
    // required extensions or queue families); otherwise a positive
    // score. The highest-scoring device wins.
    //   - Discrete GPU: +1000, integrated: +100
    //   - maxImageDimension2D as a raw capability proxy
    //   - Optional features add small bonuses
    // ---------------------------------------------------------------
    int Device::rateDeviceSuitability(VkPhysicalDevice device) {
        // ---- hard requirements ----
        // 1) must support the swapchain extension
        uint32_t extCount = 0;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extCount, nullptr);
        std::vector<VkExtensionProperties> exts(extCount);
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extCount, exts.data());

        bool hasSwapchain = false;
        for (const auto& ext : exts) {
            if (std::string(ext.extensionName) == VK_KHR_SWAPCHAIN_EXTENSION_NAME) {
                hasSwapchain = true;
                break;
            }
        }
        if (!hasSwapchain) return 0;

        // 2) must have both a graphics and a present queue family
        uint32_t qfCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &qfCount, nullptr);
        std::vector<VkQueueFamilyProperties> qfs(qfCount);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &qfCount, qfs.data());

        bool hasGraphics = false, hasPresent = false;
        for (uint32_t i = 0; i < qfCount; i++) {
            if (qfs[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) hasGraphics = true;
            VkBool32 present = VK_FALSE;
            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, mSurface->getSurface(), &present);
            if (present) hasPresent = true;
        }
        if (!hasGraphics || !hasPresent) return 0;

        // ---- scoring ----
        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(device, &props);
        VkPhysicalDeviceFeatures features;
        vkGetPhysicalDeviceFeatures(device, &features);

        int score = 0;

        // device type: strongly prefer discrete GPUs over integrated
        switch (props.deviceType) {
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:   score += 1000; break;
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: score += 100;  break;
        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:    score += 50;   break;
        case VK_PHYSICAL_DEVICE_TYPE_CPU:            score += 10;   break;
        default: break;
        }

        // raw capability: max 2D image size roughly tracks GPU tier
        score += static_cast<int>(props.limits.maxImageDimension2D);

        // optional feature bonuses
        if (features.samplerAnisotropy)    score += 50;
        if (features.geometryShader)       score += 100;
        if (features.tessellationShader)   score += 100;
        if (features.textureCompressionBC) score += 50;
        if (features.multiDrawIndirect)    score += 50;

        return score;
    }

    void Device::pickPhysicalDevice() {
        uint32_t deviceCount = 0;
        vkEnumeratePhysicalDevices(mInstance->getInstance(), &deviceCount, nullptr);
        if (deviceCount == 0) {
            throw std::runtime_error("no Vulkan-capable GPU found");
        }

        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(mInstance->getInstance(), &deviceCount, devices.data());

        // max-heap: std::pair compares by .first first, so highest score is on top
        std::priority_queue<std::pair<int, VkPhysicalDevice>> candidates;

        for (const auto& device : devices) {
            int score = rateDeviceSuitability(device);

            // log every candidate so the scoring is easy to verify
            VkPhysicalDeviceProperties props;
            vkGetPhysicalDeviceProperties(device, &props);
            std::cout << " candidate: " << props.deviceName
                << " score=" << score << std::endl;

            if (score > 0) {
                candidates.push({ score, device });
            }
        }

        if (candidates.empty()) {
            throw std::runtime_error("no suitable GPU found");
        }

        mPhysicalDevice = candidates.top().second;

        VkPhysicalDeviceProperties props;
        vkGetPhysicalDeviceProperties(mPhysicalDevice, &props);
        std::cout << "Selected GPU: " << props.deviceName
            << " (score=" << candidates.top().first << ")" << std::endl;
    }

    void Device::initQueueFamilies(VkPhysicalDevice device) {
        uint32_t count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &count, nullptr);
        std::vector<VkQueueFamilyProperties> families(count);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &count, families.data());

        for (uint32_t i = 0; i < count; i++) {
            if (families[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
                mGraphicQueueFamily = i;

            VkBool32 presentSupport = false;
            vkGetPhysicalDeviceSurfaceSupportKHR(device, i, mSurface->getSurface(), &presentSupport);
            if (presentSupport) mPresentQueueFamily = i;
        }

        if (!isQueueFamilyComplete()) {
            throw std::runtime_error("queue families incomplete");
        }
    }

    bool Device::isQueueFamilyComplete() {
        return mGraphicQueueFamily.has_value() && mPresentQueueFamily.has_value();
    }
    
    void Device::createLogicalDevice() {
        // get queue family indices
        std::set<uint32_t> uniqueFamilies = {
            mGraphicQueueFamily.value(),
            mPresentQueueFamily.value()
        };

        float priority = 1.0f;
        std::vector<VkDeviceQueueCreateInfo> queueCIs;
        for (uint32_t family : uniqueFamilies) {
            VkDeviceQueueCreateInfo ci{};
            ci.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            ci.queueFamilyIndex = family;
            ci.queueCount = 1;
            ci.pQueuePriorities = &priority;
            queueCIs.push_back(ci);
        }

        // feature only what we need in part 1
        VkPhysicalDeviceFeatures features{};
        features.samplerAnisotropy = VK_TRUE;

        VkDeviceCreateInfo ci{};
        ci.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        ci.queueCreateInfoCount = static_cast<uint32_t>(queueCIs.size());
        ci.pQueueCreateInfos = queueCIs.data();
        ci.pEnabledFeatures = &features;
        ci.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
        ci.ppEnabledExtensionNames = deviceExtensions.data();

        if (vkCreateDevice(mPhysicalDevice, &ci, nullptr, &mDevice) != VK_SUCCESS) {
            throw std::runtime_error("failed to create logical device");
        }

        vkGetDeviceQueue(mDevice, mGraphicQueueFamily.value(), 0, &mGraphicQueue);
        vkGetDeviceQueue(mDevice, mPresentQueueFamily.value(), 0, &mPresentQueue);
    }

} // namespace VKFW::vulkancore