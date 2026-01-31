#pragma once

#include "../../vulkan_context.h"

void createTextureArray(
    Geptil_VulkanContext* ctx,
    TextureArray* out_array,
    const u32 texture_count,
    const u32 size,
    const VkFormat format
);
