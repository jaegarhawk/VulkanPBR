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
		mRenderPass = createRenderPass();
		mSwapChain->createFrameBuffers(mRenderPass);

		mPipeline = createPipeline();
		recordCommandBuffers();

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

	Ref<vulkancore::Pipeline> VulkanApp::createPipeline() {
		// step 1: create Pipeline object
		auto pipeline = MakeRef<vulkancore::Pipeline>(mDevice, mRenderPass);

		// === Shaders ===
		// spv files compiled by CMake and copied to exe/spvs/
		// // entry point is "main" - Slang renames vertMain/fragMain to main in SPIR-V
		auto vertShader = MakeRef<vulkancore::Shader>(
			mDevice, "spvs/test_vert.spv",
			VK_SHADER_STAGE_VERTEX_BIT, "main");
		auto fragShader = MakeRef<vulkancore::Shader>(
			mDevice, "spvs/test_frag.spv",
			VK_SHADER_STAGE_FRAGMENT_BIT, "main");
		pipeline->setShaderGroup({ vertShader, fragShader });

		// step 3: VertexInput state — empty (no VBO, hardcoded in shader)
		// TODO: add binding descriptions and attribute descriptions
		pipeline->mVertexInputState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
		pipeline->mVertexInputState.vertexBindingDescriptionCount = 0;
		pipeline->mVertexInputState.vertexAttributeDescriptionCount = 0;
		

		// step 4: InputAssembly state
		// InputAssembly - every 3 vertices form one triangle
		pipeline->mAssemblyState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
		pipeline->mAssemblyState.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
		pipeline->mAssemblyState.primitiveRestartEnable = VK_FALSE;

		// step 5: Dynamic state — viewport + scissor
		// viewport and scissor are dynamic - set per frame in CommandBuffer
		// means we don't bake resolution into the pipeline
		pipeline->mDynamicStates = {
			VK_DYNAMIC_STATE_VIEWPORT,
			VK_DYNAMIC_STATE_SCISSOR
		};
		pipeline->mDynamicState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
		pipeline->mDynamicState.dynamicStateCount =
			(uint32_t)pipeline->mDynamicStates.size();
		pipeline->mDynamicState.pDynamicStates = pipeline->mDynamicStates.data();

		// count = 1, actual values set dynamically in cmd buffer
		pipeline->mViewportState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
		pipeline->mViewportState.viewportCount = 1;
		pipeline->mViewportState.scissorCount = 1;

		// === Rasterizer ===
		pipeline->mRasterState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
		pipeline->mRasterState.depthClampEnable = VK_FALSE;
		pipeline->mRasterState.rasterizerDiscardEnable = VK_FALSE;
		pipeline->mRasterState.polygonMode = VK_POLYGON_MODE_FILL;
		pipeline->mRasterState.lineWidth = 1.0f;
		pipeline->mRasterState.cullMode = VK_CULL_MODE_BACK_BIT;
		pipeline->mRasterState.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
		pipeline->mRasterState.depthBiasEnable = VK_FALSE;

		// === Multisample state - disabled, TODO: enable MSAA later ===
		pipeline->mMultisampleState.sType = 
			VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
		pipeline->mMultisampleState.sampleShadingEnable = VK_FALSE;
		pipeline->mMultisampleState.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

		// === ColorBlend - no blending, output replaces ===
		// TODO: enable blending for transparent materials
		VkPipelineColorBlendAttachmentState blendAttachment{};
		blendAttachment.colorWriteMask =
			VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
			VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
		blendAttachment.blendEnable = VK_FALSE;
		pipeline->pushBlendAttachment(blendAttachment);

		pipeline->mBlendState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
		pipeline->mBlendState.logicOpEnable = VK_FALSE;
		pipeline->mBlendState.attachmentCount =
			(uint32_t)pipeline->mBlendAttachmentStates.size();
		pipeline->mBlendState.pAttachments =
			pipeline->mBlendAttachmentStates.data();


		// === DepthStencil — disabled, no depth buffer yet ===
		//  TODO: enable depth test and depth write
		pipeline->mDepthStencilState.sType =
			VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
		pipeline->mDepthStencilState.depthTestEnable = VK_FALSE;
		pipeline->mDepthStencilState.depthWriteEnable = VK_FALSE;

		// === Pipeline layout — empty (no descriptor sets, no push constants ===
		// TODO: add descriptor set layouts for UBO
		pipeline->mPipelineLayoutInfo.sType =
			VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
		pipeline->mPipelineLayoutInfo.setLayoutCount = 0;
		pipeline->mPipelineLayoutInfo.pushConstantRangeCount = 0;

		pipeline->build();
		return pipeline;
	}

	void VulkanApp::recordCommandBuffers() {
		//  Prepare framebuffers / extent / count
		auto framebuffers = mSwapChain->getSwapChainFramebuffers();
		auto extent = mSwapChain->getSwapChainExtent();
		uint32_t count = mSwapChain->getImageCount();

		mCommandBuffers.resize(count);
		for (uint32_t i = 0; i < count; i++) {
			mCommandBuffers[i] = MakeRef<vulkancore::CommandBuffer>(mDevice, mCommandPool);

			// begin recording
			mCommandBuffers[i]->beginCommandBuffer();

			VkClearValue clearColor{};
			clearColor.color = { 0.0f, 0.2f, 0.4f, 1.0f };
			
			VkRenderPassBeginInfo rpInfo{};
			rpInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
			rpInfo.renderPass = mRenderPass->getRenderPass();
			rpInfo.framebuffer = framebuffers[i];
			rpInfo.renderArea.offset = { 0, 0 };
			rpInfo.renderArea.extent = extent;
			rpInfo.clearValueCount = 1;
			rpInfo.pClearValues = &clearColor;

			mCommandBuffers[i]->beginRenderPass(rpInfo);

			// bind graphics pipeline
			mCommandBuffers[i]->bindGraphicPipeline(mPipeline);

			VkViewport viewport{};
			viewport.x = 0.0f;
			viewport.y = static_cast<float>(extent.height);
			viewport.width = static_cast<float>(extent.width);
			viewport.height = -static_cast<float>(extent.height);
			viewport.minDepth = 0.0f;
			viewport.maxDepth = 1.0f;
			vkCmdSetViewport(mCommandBuffers[i]->getCommandBuffer(), 0, 1, &viewport);

			VkRect2D scissor{};
			scissor.offset = { 0,0 };
			scissor.extent = extent;

			vkCmdSetScissor(mCommandBuffers[i]->getCommandBuffer(), 0, 1, &scissor); // a partial rendering would have us shrink the scissor here

			mCommandBuffers[i]->draw(3);

			mCommandBuffers[i]->endRenderPass();
			mCommandBuffers[i]->endCommandBuffer();

		}
	}

	void VulkanApp::mainLoop() {
		while (!mWindow->shouldClose()) {
			mWindow->pollEvents();
			drawFrame();
		}
		vkDeviceWaitIdle(mDevice->getDevice());
	}

	void VulkanApp::drawFrame() {
		uint32_t imageIndex = 0;
		vkAcquireNextImageKHR(mDevice->getDevice(), mSwapChain->getSwapChain(), UINT64_MAX, VK_NULL_HANDLE, VK_NULL_HANDLE, &imageIndex);

		VkCommandBuffer cmd = mCommandBuffers[imageIndex]->getCommandBuffer();

		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
		submitInfo.commandBufferCount = 1;
		submitInfo.pCommandBuffers = &cmd;
		vkQueueSubmit(mDevice->getGraphicQueue(), 1, &submitInfo, VK_NULL_HANDLE);
		vkQueueWaitIdle(mDevice->getGraphicQueue());

		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		presentInfo.swapchainCount = 1;
		auto sc = mSwapChain->getSwapChain();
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