#include "renderPass.h"
#include <stdexcept>

namespace VKFW::vulkancore {

    void SubPass::validate() const {
        // TODO: add support for a subpass without color output
        if (mColorAttachmentReferences.empty())
            throw std::runtime_error("SubPass: Color attachment references are empty");
    }

    RenderPass::RenderPass(const Ref<Device>& device)
        : mDevice(device) {
    }

    RenderPass::~RenderPass() {
        if (mRenderPass != VK_NULL_HANDLE) {
            vkDestroyRenderPass(mDevice->getDevice(), mRenderPass, nullptr);
        }
    }

    void RenderPass::addAttachment(const VkAttachmentDescription& desc) {
        mAttachmentDescriptions.push_back(desc);
    }

    void RenderPass::addSubpass(const SubPass& subpass) {
        mSubPasses.push_back(subpass);
    }

    void RenderPass::addDependency(const VkSubpassDependency& dep) {
        mDependencies.push_back(dep);
    }

    void RenderPass::buildRenderPass() {
        // TODO L7.1: validate (throw if mSubPasses or mAttachmentDescriptions are empty)
        if (mSubPasses.empty() || mAttachmentDescriptions.empty())
            throw std::runtime_error("RenderPass: subpasses or attachments are empty");

        // validate each subpass (loop and call sp.validate())
        for (const auto& sp : mSubPasses) sp.validate();
        std::vector<VkSubpassDescription> subpassDescs(mSubPasses.size()); // assemble VkSubpassDescription array from our SubPass objects
        for (size_t i = 0; i < mSubPasses.size(); i++) {
            const auto& sp = mSubPasses[i];
            VkSubpassDescription& desc = subpassDescs[i]; 
            desc = {};
            desc.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
            desc.inputAttachmentCount = static_cast<uint32_t>(sp.mInputAttachmentReferences.size());
            desc.pInputAttachments = sp.mInputAttachmentReferences.empty() ? nullptr : sp.mInputAttachmentReferences.data();
            desc.colorAttachmentCount = static_cast<uint32_t>(sp.mColorAttachmentReferences.size());
            desc.pColorAttachments = sp.mColorAttachmentReferences.data();
            desc.pDepthStencilAttachment = sp.mDepthStencilAttachmentReference ? &(*sp.mDepthStencilAttachmentReference) : nullptr;
            desc.pResolveAttachments = sp.mResolveAttachmentReference ? &(*sp.mResolveAttachmentReference) : nullptr;
        }

        // fill VkRenderPassCreateInfo
        VkRenderPassCreateInfo ci{};
        ci.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        ci.attachmentCount = static_cast<uint32_t>(mAttachmentDescriptions.size());
        ci.pAttachments = mAttachmentDescriptions.data();
        ci.subpassCount = static_cast<uint32_t>(subpassDescs.size());
        ci.pSubpasses = subpassDescs.data();
        ci.dependencyCount = static_cast<uint32_t>(mDependencies.size());
        ci.pDependencies = mDependencies.empty() ? nullptr : mDependencies.data();

       
        if (vkCreateRenderPass(mDevice->getDevice(), &ci, nullptr, &mRenderPass) != VK_SUCCESS)
            throw std::runtime_error("Failed to create RenderPass");
        
    }

} // namespace VKFW::vulkancore