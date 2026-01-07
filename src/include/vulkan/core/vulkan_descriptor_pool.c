#include "vulkan_descriptor_pool.h"
#include "../../logger/logger.h"
#include "vulkan/vulkan_core.h"

VkResult createDescriptorPool(Geptil_VulkanContext* ctx) {
    VkDescriptorPoolSize poolSizes[2] = {
        {
            .type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .descriptorCount = ctx->maxFramesInFlight
        },
        {
            .type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            .descriptorCount = 10
        }
    };

    VkDescriptorPoolCreateInfo poolInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .poolSizeCount = 2,
        .pPoolSizes = poolSizes,
        .maxSets = ctx->maxFramesInFlight + 10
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