#pragma once
#include <vulkan/vulkan.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "vulkan_context.h"

// Memory utils
uint32_t findMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties);

// Buffer utils
VkResult createBuffer(
    Geptil_VulkanContext* ctx,
    VkDeviceSize size,
    VkBufferUsageFlags usage,
    VkMemoryPropertyFlags properties,
    VkBuffer* buffer,
    VkDeviceMemory* bufferMemory
);

// Image utils
VkResult createImage(
    Geptil_VulkanContext* ctx,
    uint32_t width,
    uint32_t height,
    VkFormat format,
    VkImageTiling tiling,
    VkImageUsageFlags usage,
    VkMemoryPropertyFlags properties,
    VkImage* image,
    VkDeviceMemory* imageMemory
);

VkImageView createImageView(
    VkDevice device,
    VkImage image,
    VkFormat format,
    VkImageAspectFlags aspectFlags
);

// Command helpers
VkCommandBuffer beginSingleTimeCommands(Geptil_VulkanContext* ctx);
void endSingleTimeCommands(Geptil_VulkanContext* ctx, VkCommandBuffer commandBuffer);

// Transitions and copies
void transitionImageLayout(
    Geptil_VulkanContext* ctx,
    VkImage image,
    VkFormat format,
    VkImageLayout oldLayout,
    VkImageLayout newLayout
);

void copyBufferToImage(
    Geptil_VulkanContext* ctx,
    VkBuffer buffer,
    VkImage image,
    uint32_t width,
    uint32_t height
);
