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

		mSwapChain = MakeRef<vulkancore::SwapChain>(mDevice, mWindow, mSurface);

		// RenderPass + createFrameBuffers
		mRenderPass = createRenderPass();
		mSwapChain->createFrameBuffers(mRenderPass);
	}

	Ref<vulkancore::RenderPass> VulkanApp::createRenderPass() {
		
		auto rp = MakeRef<vulkancore::RenderPass>(mDevice);

		VkAttachmentDescription color{};
		color.format = mSwapChain->getSwapChainImageFormat();
		color.samples = VK_SAMPLE_COUNT_1_BIT;
		color.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
		color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
		color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		color.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		color.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
		rp->addAttachment(color);

		VkAttachmentReference colorRef{};
		colorRef.attachment = 0;
		colorRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
		
		vulkancore::SubPass subpass;
		subpass.addColorAttachmentReference(colorRef);
		rp->addSubpass(subpass);

		VkSubpassDependency dep1{};
		dep1.srcSubpass = VK_SUBPASS_EXTERNAL;
		dep1.dstSubpass = 0;
		dep1.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		dep1.srcAccessMask = 0;
		dep1.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		dep1.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
		rp->addDependency(dep1);

		rp->buildRenderPass();

		return rp;
	}

	void VulkanApp::mainLoop() {
		while (!mWindow->shouldClose()) {
			mWindow->pollEvents();
			drawFrame();
		}
		vkDeviceWaitIdle(mDevice->getDevice());
	}

	void VulkanApp::drawFrame() {
		// STEP 1: acquire next swapchain image
		// vkAcquireNextImageKHR with UINT64-MAX timeout, NULL semaphore + NULL fence
		// (we leave both null on purpose - validation will warn every frame, fix later on)

		uint32_t imageIndex = 0;
		vkAcquireNextImageKHR(mDevice->getDevice(), mSwapChain->getSwapChain(), UINT64_MAX, VK_NULL_HANDLE, VK_NULL_HANDLE, &imageIndex);

		// STEP 2: allocate a one-time command buffer
		// VkCommandBufferAllocateInfo: pool, primary level, count=1
		// vkAllocateCommandBuffers
		// vkBeginCommandBuffer with ONE_TIME_SUBMIT_BIT

		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandPool = mCommandPool->getCommandPool();
		allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		allocInfo.commandBufferCount = 1;

		VkCommandBuffer cmd;
		vkAllocateCommandBuffers(mDevice->getDevice(), &allocInfo, &cmd);

		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
		beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
		vkBeginCommandBuffer(cmd, &beginInfo);

		// STEP 3: record render pass wtih blue clear
		// VkRenderPassBeginInfo: renderPass, framebuffer=[imageIndex],
		//	renderArea = full extent, 1 clear value
		// vkCmdBeginRenderPass (SUBPASS_CONTENTS_INLINE)
		// ...no draw calls in L7...
		// vkCmdEndRenderPass + vkEndCommandBuffer

		VkClearValue clearColor{};
		clearColor.color = { 0.0f, 0.2f, 0.4f, 1.0f };
		VkRenderPassBeginInfo rpInfo{};
		rpInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		rpInfo.renderPass = mRenderPass->getRenderPass();
		rpInfo.framebuffer = mSwapChain->getSwapChainFramebuffers()[imageIndex];
		rpInfo.renderArea.offset = { 0,0 };
		rpInfo.renderArea.extent = mSwapChain->getSwapChainExtent();
		rpInfo.clearValueCount = 1;
		rpInfo.pClearValues = &clearColor;
		
		// STEP 4: submit + brute-force sync
		// VkSubmitInfo with the cmd buffer, no wait/signal semphores yet
		// vkQueueSubmit(graphicQueue), then vkQueueWaitIdle (will be replaced later)
		// vkFreeCommandBuffers (one-time-use pattern)

		vkCmdBeginRenderPass(cmd, &rpInfo, VK_SUBPASS_CONTENTS_INLINE);
		// do nothing
		vkCmdEndRenderPass(cmd);
		vkEndCommandBuffer(cmd);

		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &cmd;
		vkQueueSubmit(mDevice->getGraphicQueue(), 1, &submitInfo, VK_NULL_HANDLE); //to be replaced later
		
		vkQueueWaitIdle(mDevice->getGraphicQueue());

		vkFreeCommandBuffers(mDevice->getDevice(), mCommandPool->getCommandPool(), 1, &cmd);

		// STEP 5: Present
		// VkPresentInfoKHR with the swapchain handle and imageIndex
		// vkQueuePresentKHR(presentQueue)

		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		presentInfo.swapchainCount = 1;
		VkSwapchainKHR sc = mSwapChain->getSwapChain();
		presentInfo.pSwapchains = &sc;
		presentInfo.pImageIndices = &imageIndex;

		vkQueuePresentKHR(mDevice->getPresentQueue(), &presentInfo);
	}

	void VulkanApp::cleanUp() {
		// reverse order reset: newest member first
		mSwapChain.reset();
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