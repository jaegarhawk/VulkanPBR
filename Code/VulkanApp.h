#pragma once
#include "Common.h"
#include "platform/Window.h"
#include "vulkancore/Instance.h"
#include "vulkancore/WindowSurface.h"
#include "vulkancore/Device.h"
#include "vulkancore/CommandPool.h"
#include "vulkancore/SwapChain.h"
#include "vulkancore/RenderPass.h"
#include "vulkancore/Shader.h"
#include "vulkancore/Pipeline.h"
#include "vulkancore/CommandBuffer.h"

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
		// TODO: onMouseMove
		// TODO: onKeyMove

		Ref<vulkancore::RenderPass> createRenderPass();
		Ref<vulkancore::Pipeline> createPipeline();
		void recordCommandBuffers();
		void drawFrame();

	private:
		Ref<platform::Window> mWindow;
		Ref<vulkancore::Instance> mInstance;
		Ref<vulkancore::WindowSurface> mSurface;
		Ref<vulkancore::Device>	mDevice{ nullptr };
		Ref<vulkancore::CommandPool> mCommandPool{ nullptr };
		Ref<vulkancore::SwapChain> mSwapChain{ nullptr };
		Ref<vulkancore::RenderPass> mRenderPass{ nullptr };
		Ref<vulkancore::Pipeline> mPipeline{ nullptr };
		std::vector<Ref<vulkancore::CommandBuffer>> mCommandBuffers; // one per framebuffer

		int mWidth{ 1280 }, mHeight{ 720 };
		bool mFramebufferResized{ false };
	};
}