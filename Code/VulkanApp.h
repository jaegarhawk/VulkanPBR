#pragma once
#include "Common.h"
#include "platform/Window.h"
#include "vulkancore/Instance.h"
#include "vulkancore/WindowSurface.h"
#include "vulkancore/Device.h"
#include "vulkancore/CommandPool.h"
#include "vulkancore/SwapChain.h"

namespace VKFW {
	class VulkanApp {
	public:
		void run();

	private:
		void initWindow();
		void initVulkan();
		Ref<vulkancore::RenderPass> createRenderPass();
		void mainLoop();
		void drawFrame();
		void cleanUp();

		void onResize(int w, int h);
		// TODO: onMouseMove
		// TODO: onKeyMove

		Ref<platform::Window> mWindow;
		Ref<vulkancore::Instance> mInstance;
		Ref<vulkancore::WindowSurface> mSurface;
		Ref<vulkancore::Device>	mDevice{ nullptr };
		Ref<vulkancore::CommandPool> mCommandPool{ nullptr };
		Ref<vulkancore::SwapChain> mSwapChain{ nullptr };
		int mWidth{ 1280 }, mHeight{ 720 };
		bool mFramebufferResized{ false };
	};
}