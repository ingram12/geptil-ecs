#include "vulkan_descriptor_pool.h"
#include "../../logger/logger.h"
#include "vulkan/vulkan_core.h"

VkResult createDescriptorPool(Geptil_VulkanContext* ctx) {
    VkDescriptorPoolSize poolSize = {
        .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .descriptorCount = ctx->maxFramesInFlight
    };

    VkDescriptorPoolCreateInfo poolInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .poolSizeCount = 1,
        .pPoolSizes = &poolSize,
        .maxSets = ctx->maxFramesInFlight
    };

    if (vkCreateDescriptorPool(
            ctx->device,
            &poolInfo,
            NULL,
            &ctx->descriptorPool) != VK_SUCCESS) {
        LOG_ERROR("Failed to create descriptor pool");
    }

    LOG_INFO("Command pool created successfully");
    return VK_SUCCESS;
}