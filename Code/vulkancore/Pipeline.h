#pragma once
#include "vk_common.h"
#include "Device.h"
#include "Shader.h"
#include "RenderPass.h"

namespace VKFW::vulkancore {

    class Pipeline {
    public:
        Pipeline(const Ref<Device>& device, const Ref<RenderPass>& renderPass);
        ~Pipeline();

        [[nodiscard]] VkPipeline       getPipeline()       const { return mPipeline; }
        [[nodiscard]] VkPipelineLayout getPipelineLayout() const { return mLayout; }

        void setShaderGroup(const std::vector<Ref<Shader>>& shaders);
        void pushBlendAttachment(const VkPipelineColorBlendAttachmentState& state);
        void build();

    public:
        // all pipeline states are public so VulkanApp can configure them directly
        VkPipelineVertexInputStateCreateInfo   mVertexInputState{};
        VkPipelineInputAssemblyStateCreateInfo mAssemblyState{};
        VkPipelineViewportStateCreateInfo      mViewportState{};
        VkPipelineRasterizationStateCreateInfo mRasterState{};
        VkPipelineDynamicStateCreateInfo       mDynamicState{};
        VkPipelineMultisampleStateCreateInfo   mMultisampleState{};
        VkPipelineColorBlendStateCreateInfo    mBlendState{};
        VkPipelineDepthStencilStateCreateInfo  mDepthStencilState{};
        VkPipelineLayoutCreateInfo             mPipelineLayoutInfo{};

        std::vector<VkPipelineColorBlendAttachmentState> mBlendAttachmentStates{};
        std::vector<VkDynamicState>                      mDynamicStates{};
        // TODO L11: add std::vector<VkVertexInputBindingDescription>
        // TODO L11: add std::vector<VkVertexInputAttributeDescription>
        // TODO L12: add std::vector<VkDescriptorSetLayout> for UBO

    private:
        VkPipeline       mPipeline{ VK_NULL_HANDLE };
        VkPipelineLayout mLayout{ VK_NULL_HANDLE };
        Ref<Device>      mDevice{ nullptr };
        Ref<RenderPass>  mRenderPass{ nullptr };
        std::vector<Ref<Shader>> mShaders{};
    };

}