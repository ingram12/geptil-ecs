#pragma once

#include "../vulkan_context.h"

void createCameraUniformBuffers(Geptil_VulkanContext* ctx);
void copyBuffer(Geptil_VulkanContext* ctx, VkBuffer srcBuffer, VkBuffer dstBuffer, VkDeviceSize size);

void createVertexSolidBuffer(Geptil_VulkanContext* ctx);
void createVertexTexBuffer(Geptil_VulkanContext* ctx);
void createVertexPBRBuffer(Geptil_VulkanContext* ctx);
void createIndexGlobalBuffer(Geptil_VulkanContext* ctx);
