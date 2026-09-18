#pragma once
#include "vk_common.h"
#include "device.h"
#include "commandPool.h"
#include "pipeline.h"

namespace VKFW::vulkancore {

    class CommandBuffer {
    public:
        CommandBuffer(const Ref<Device>& device, const Ref<CommandPool>& commandPool);
        ~CommandBuffer();

        [[nodiscard]] VkCommandBuffer getCommandBuffer() const { return mCommandBuffer; }

        void beginCommandBuffer(VkCommandBufferUsageFlags flags = 0);
        void endCommandBuffer();

        void beginRenderPass(const VkRenderPassBeginInfo& rpInfo,
            VkSubpassContents contents = VK_SUBPASS_CONTENTS_INLINE);
        void endRenderPass();

        void bindGraphicPipeline(const Ref<Pipeline>& pipeline);
        void draw(uint32_t vertexCount);

        // TODO L11: void bindVertexBuffer(...)
        // TODO L13: void bindIndexBuffer(...)
        // TODO L12: void bindDescriptorSet(...)
        // TODO Part2: void pushConstants(...)
        // TODO L14: void copyBufferToBuffer(...)
        // TODO L14: void copyBufferToImage(...)
        // TODO L14: void transferImageLayout(...)

    private:
        VkCommandBuffer    mCommandBuffer{ VK_NULL_HANDLE };
        Ref<CommandPool>   mCommandPool{ nullptr };
        Ref<Device>        mDevice{ nullptr };
    };

}