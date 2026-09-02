#include "WindowSurface.h"
#include <stdexcept>

namespace VKFW::vulkancore {

    WindowSurface::WindowSurface(Ref<Instance> instance, Ref<platform::Window> window)
        : mInstance(instance)
    {
        // TODO L4.4: glfwCreateWindowSurface
    }

    WindowSurface::~WindowSurface() {
        // TODO L4.4: vkDestroySurfaceKHR
    }

}