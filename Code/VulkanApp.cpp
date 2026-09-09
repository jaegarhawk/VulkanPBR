#include "VulkanApp.h"

namespace VKFW {
	void VulkanApp::run() {
		initWindow();
		initVulkan();
		mainLoop();
		cleanUp();
	}

	void VulkanApp::initWindow() {
		mWindow = MakeRef<platform::Window>(mWidth, mHeight);
		mWindow->setOnResize(
			[this](int w, int h) {
				this->onResize(w, h);
			}
		);
	}

	void VulkanApp::initVulkan() {
		mInstance = MakeRef<vulkancore::Instance>(true);
		mSurface = MakeRef<vulkancore::WindowSurface>(mInstance, mWindow);
		mDevice = MakeRef<vulkancore::Device>(mInstance, mSurface);
		mCommandPool = MakeRef<vulkancore::CommandPool>(mDevice);

		std::cout << "Instance + Surface Ready\n";
	}

	void VulkanApp::mainLoop() {
		while (!mWindow->shouldClose()) {
			mWindow->pollEvents();
		}
	}

	void VulkanApp::cleanUp() {
		mCommandPool.reset();
		mDevice.reset();
		mSurface.reset();
		mInstance.reset();
		mWindow.reset();
	}

	void VulkanApp::onResize(int w, int h) {
		mWidth = w;
		mHeight = h;
		mFramebufferResized = true;
		std::cout << "resized:" << w << "x" << h << std::endl;
	}
}