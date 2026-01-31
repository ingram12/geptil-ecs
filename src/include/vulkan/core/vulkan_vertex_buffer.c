#include "vulkan_vertex_buffer.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../vulkan_utils.h"

void copyBuffer(Geptil_VulkanContext* ctx, VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size) {
    VkCommandBuffer commandBuffer = beginSingleTimeCommands(ctx);

    VkBufferCopy copyRegion = {};
    copyRegion.size = size;
    vkCmdCopyBuffer(commandBuffer, srcBuffer, dstBuffer, 1, &copyRegion);

    endSingleTimeCommands(ctx, commandBuffer);
}

void createVertexBuffer(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(ctx->vertices[0]) * ctx->vertices_size;

    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;
    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &stagingBuffer,
        &stagingBufferMemory
    );

    void* data;
    vkMapMemory(ctx->device, stagingBufferMemory, 0, bufferSize, 0, &data);
        memcpy(data, ctx->vertices, (size_t) bufferSize);
    vkUnmapMemory(ctx->device, stagingBufferMemory);

    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &ctx->vertexBuffer,
        &ctx->vertexBufferMemory
    );

    copyBuffer(ctx, stagingBuffer, ctx->vertexBuffer, bufferSize);

    vkDestroyBuffer(ctx->device, stagingBuffer, NULL);
    vkFreeMemory(ctx->device, stagingBufferMemory, NULL);
}

void createIndexBuffer(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(ctx->indices[0]) * ctx->indices_size;

    VkBuffer stagingBuffer;
    VkDeviceMemory stagingBufferMemory;
    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
        VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
        &stagingBuffer,
        &stagingBufferMemory
    );

    void* data;
    vkMapMemory(ctx->device, stagingBufferMemory, 0, bufferSize, 0, &data);
    memcpy(data, ctx->indices, (size_t) bufferSize);
    vkUnmapMemory(ctx->device, stagingBufferMemory);

    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &ctx->indexBuffer,
        &ctx->indexBufferMemory
    );

    copyBuffer(ctx,stagingBuffer, ctx->indexBuffer, bufferSize);

    vkDestroyBuffer(ctx->device, stagingBuffer, NULL);
    vkFreeMemory(ctx->device, stagingBufferMemory, NULL);
}

void createCameraUniformBuffers(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(CameraUBO);
    u32 count = ctx->maxFramesInFlight;

    ctx->cameraUniformBuffers = malloc(sizeof(VkBuffer) * count);
    ctx->cameraUniformBuffersMemory = malloc(sizeof(VkDeviceMemory) * count);
    ctx->cameraUniformBuffersMapped = malloc(sizeof(void*) * count);

    for (u32 i = 0; i < count; i++) {
        createBuffer(
            ctx,
            bufferSize,
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            &ctx->cameraUniformBuffers[i],
            &ctx->cameraUniformBuffersMemory[i]
        );

        vkMapMemory(
            ctx->device,
            ctx->cameraUniformBuffersMemory[i],
            0,
            bufferSize,
            0,
            &ctx->cameraUniformBuffersMapped[i]
        );
    }
}

void createVertexSolidBuffer(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(VertexSolid) * ctx->vertexCount;

    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &ctx->VertexSolidBuffer,
        &ctx->VertexSolidBufferMemory
    );
}

void createVertexTexBuffer(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(VertexTex) * ctx->vertexCount;

    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &ctx->VertexTexBuffer,
        &ctx->VertexTexBufferMemory
    );
}


void createVertexPBRBuffer(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(VertexPBR) * ctx->vertexCount;

    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &ctx->VertexPBRBuffer,
        &ctx->VertexPBRBufferMemory
    );
}

void createIndexGlobalBuffer(Geptil_VulkanContext* ctx) {
    VkDeviceSize bufferSize = sizeof(u32) * ctx->indexCount;

    createBuffer(
        ctx,
        bufferSize,
        VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
        VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
        &ctx->indexGlobalBuffer,
        &ctx->indexGlobalBufferMemory
    );
}