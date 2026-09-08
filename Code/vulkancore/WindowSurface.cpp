#include "WindowSurface.h"
#include <stdexcept>

namespace VKFW::vulkancore {

    WindowSurface::WindowSurface(Ref<Instance> instance, Ref<platform::Window> window)
        : mInstance(instance)
    {
        // TODO L4.4: glfwCreateWindowSurface
        if (glfwCreateWindowSurface(instance->getInstance(), window->getWindow(), nullptr, &mSurface) != VK_SUCCESS) {
            throw std::runtime_error("failed to create window surface");
        }
    }

    WindowSurface::~WindowSurface() {
        // TODO L4.4: vkDestroySurfaceKHR
        if (mSurface != VK_NULL_HANDLE) {
            vkDestroySurfaceKHR(mInstance->getInstance(), mSurface, nullptr);
        }
    }

}