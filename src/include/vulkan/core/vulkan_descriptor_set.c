#include "vulkan_descriptor_set.h"
#include "../../logger/logger.h"
#include "vulkan/vulkan_core.h"

void createCameraDescriptorSets(Geptil_VulkanContext* ctx) {
    ctx->cameraDescriptorSets = malloc(
        sizeof(VkDescriptorSet) * ctx->maxFramesInFlight
    );

    VkDescriptorSetLayout* layouts = malloc(
        sizeof(VkDescriptorSetLayout) * ctx->maxFramesInFlight
    );

    for (u32 i = 0; i < ctx->maxFramesInFlight; i++) {
        layouts[i] = ctx->cameraDescriptorSetLayout;
    }

    VkDescriptorSetAllocateInfo allocInfo = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = ctx->descriptorPool,
        .descriptorSetCount = ctx->maxFramesInFlight,
        .pSetLayouts = layouts
    };

    if (vkAllocateDescriptorSets(
            ctx->device,
            &allocInfo,
            ctx->cameraDescriptorSets) != VK_SUCCESS) {
        LOG_ERROR("Failed to allocate camera descriptor sets");
    }

    free(layouts);
}

void updateCameraDescriptorSets(Geptil_VulkanContext* ctx) {
    for (u32 i = 0; i < ctx->maxFramesInFlight; i++) {
        VkDescriptorBufferInfo bufferInfo = {
            .buffer = ctx->cameraUniformBuffers[i],
            .offset = 0,
            .range  = sizeof(CameraUBO)
        };

        VkWriteDescriptorSet descriptorWrite = {
            .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstSet = ctx->cameraDescriptorSets[i],
            .dstBinding = 0,
            .dstArrayElement = 0,
            .descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
            .descriptorCount = 1,
            .pBufferInfo = &bufferInfo
        };

        vkUpdateDescriptorSets(
            ctx->device,
            1,
            &descriptorWrite,
            0,
            NULL
        );
    }
}
