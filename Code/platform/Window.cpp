#include "Window.h"

namespace VKFW::platform {
	Window::Window(int width, int height):mWidth(width),mHeight(height) {
		if (!glfwInit()) {
			throw std::runtime_error("glfwInit failed");
		}

		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

		mWindow = glfwCreateWindow(mWidth, mHeight, "Vulkan Window", nullptr, nullptr);

		if (!mWindow) {
			glfwTerminate();
			throw std::runtime_error("glfwCreateWindow failed");
		}
	}
	Window::~Window() {
		if (mWindow) glfwDestroyWindow(mWindow);
		glfwTerminate();
	}

	bool Window::shouldClose() const {
		return mWindow && glfwWindowShouldClose(mWindow);
	}
	void Window::pollEvents() {
		glfwPollEvents();
	}
}