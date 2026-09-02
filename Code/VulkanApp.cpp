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
	}

	void VulkanApp::initVulkan() {

	}

	void VulkanApp::mainLoop() {
		while (!mWindow->shouldClose()) {
			mWindow->pollEvents();
		}
	}

	void VulkanApp::cleanUp() {
		mWindow.reset();
	}
}