#pragma once
#include "Common.h"
#include "platform/Window.h"

namespace VKFW {
	class VulkanApp {
	public:
		void run();

	private:
		void initWindow();
		void initVulkan();
		void mainLoop();
		void cleanUp();
		void onResize(int w, int h);

		Ref<platform::Window> mWindow;
		int mWidth{ 1280 }, mHeight{ 720 };
		bool mFramebufferResized{ false };
	};
}