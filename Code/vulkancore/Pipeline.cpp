#include "Pipeline.h"

namespace VKFW::vulkancore {

    Pipeline::Pipeline(const Ref<Device>& device, const Ref<RenderPass>& renderPass)
        : mDevice(device), mRenderPass(renderPass) {
    }

    Pipeline::~Pipeline() {
        if (mLayout != VK_NULL_HANDLE)
            vkDestroyPipelineLayout(mDevice->getDevice(), mLayout, nullptr);
        if (mPipeline != VK_NULL_HANDLE)
            vkDestroyPipeline(mDevice->getDevice(), mPipeline, nullptr);
    }

    void Pipeline::setShaderGroup(const std::vector<Ref<Shader>>& shaders) {
        mShaders = shaders;
    }

    void Pipeline::pushBlendAttachment(const VkPipelineColorBlendAttachmentState& state) {
        mBlendAttachmentStates.push_back(state);
    }

    void Pipeline::build() {
        // build VkPipelineShaderStageCreateInfo[] from mShaders
        //   for each shader: sType, stage, module, pName (entryPoint c_str)

        std::vector<VkPipelineShaderStageCreateInfo> stages;
        for (const auto& shader : mShaders) {
            VkPipelineShaderStageCreateInfo s{};
            s.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
            s.stage = shader->getShaderStage();
            s.module = shader->getShaderModule();
            s.pName = shader->getEntryPoint().c_str();
            stages.push_back(s);
        }

        // wire blend attachments into mBlendState
        //   attachmentCount = mBlendAttachmentStates.size(), pAttachments = data()

        mBlendState.attachmentCount = static_cast<uint32_t>(mBlendAttachmentStates.size());
        mBlendState.pAttachments = mBlendAttachmentStates.data();

        //  wire dynamic states into mDynamicState
        //   dynamicStateCount = mDynamicStates.size(), pDynamicStates = data()

        mDynamicState.dynamicStateCount = static_cast<uint32_t>(mDynamicStates.size());
        mDynamicState.pDynamicStates = mDynamicStates.data();

        // create pipeline layout
        //   destroy old mLayout if not null (L15 rebuild support)
        //   vkCreatePipelineLayout with mPipelineLayoutInfo, error on failure

        if (mLayout != VK_NULL_HANDLE) {
            vkDestroyPipelineLayout(mDevice->getDevice(), mLayout, nullptr);
            mLayout = VK_NULL_HANDLE;
        }

        if (vkCreatePipelineLayout(mDevice->getDevice(), &mPipelineLayoutInfo, nullptr, &mLayout) != VK_SUCCESS) {
            throw std::runtime_error("failed to create pipeline layout");
        }

        // build VkGraphicsPipelineCreateInfo
        //   - sType, stageCount + pStages
        //   - all 8 state pointers (pVertexInputState, pInputAssemblyState, pViewportState,
        //     pRasterizationState, pMultisampleState, pColorBlendState, pDynamicState, pDepthStencilState)
        //   - layout = mLayout, renderPass = mRenderPass->getRenderPass(), subpass = 0
        //   - basePipelineHandle = VK_NULL_HANDLE, basePipelineIndex = -1

        VkGraphicsPipelineCreateInfo ci{};
        ci.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        ci.stageCount = static_cast<uint32_t>(stages.size());
        ci.pStages = stages.data();
        ci.pVertexInputState = &mVertexInputState;
        ci.pInputAssemblyState = &mAssemblyState;
        ci.pViewportState = &mViewportState;
        ci.pRasterizationState = &mRasterState;
        ci.pMultisampleState = &mMultisampleState;
        ci.pColorBlendState = &mBlendState;
        ci.pDynamicState = &mDynamicState;
        ci.pDepthStencilState = &mDepthStencilState;
        ci.layout = mLayout;
        ci.renderPass = mRenderPass->getRenderPass();
        ci.subpass = 0;
        ci.basePipelineHandle = VK_NULL_HANDLE;
        ci.basePipelineIndex = -1;

        // vkCreateGraphicsPipelines
        //   destroy old mPipeline if not null first (L15 rebuild support)

        if (mPipeline != VK_NULL_HANDLE) {
            vkDestroyPipeline(mDevice->getDevice(), mPipeline, nullptr);
            mPipeline = VK_NULL_HANDLE;
        }
        if (vkCreateGraphicsPipelines(mDevice->getDevice(), VK_NULL_HANDLE, 1, &ci, nullptr, &mPipeline) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create graphics pipeline");
        }
    }

}