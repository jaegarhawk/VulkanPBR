#pragma once
#include "../vulkancore/Device.h"
#include "../vulkancore/RenderPass.h"

namespace VKFW::factories {
	class RenderPassFactory {
	public:
		static Ref<vulkancore::RenderPass> CreateSimpleRenderPass(const Ref<vulkancore::Device>& device, VkFormat colorFormat);
	};
}