#include "textures_array.h"
#include "../../vulkan_utils.h"
#include "../../../logger/logger.h"

VkDescriptorSetLayout createDescriptorSetLayout(VkDevice device);
VkDescriptorSet allocateDescriptorSet(VkDevice device, VkDescriptorPool descriptor_pool, VkDescriptorSetLayout layout);
void updateDescriptorSet(VkDevice device, VkDescriptorSet descriptor_set, VkSampler sampler, VkImageView array_image_view);

void createTextureArray(
    Geptil_VulkanContext* ctx,
    TextureArray* out_array,
    const u32 texture_count,
    const u32 width,
    const u32 height,
    const VkFormat format
) {
    VkDevice device = ctx->device;

    out_array->count  = texture_count;
    out_array->width  = width;
    out_array->height = height;
    out_array->format = format;

    /*--------------------------------------------------------------------------
     * 1. Создаём ОДИН VkImage с arrayLayers = texture_count
     *------------------------------------------------------------------------*/
    VkImageCreateInfo image_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
        .imageType = VK_IMAGE_TYPE_2D,
        .format = format,
        .extent = {
            .width  = width,
            .height = height,
            .depth  = 1
        },
        .mipLevels = 1,
        .arrayLayers = texture_count,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .tiling = VK_IMAGE_TILING_OPTIMAL,
        .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
        .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
    };

    if (vkCreateImage(device, &image_info, NULL, &out_array->image) != VK_SUCCESS) {
        LOG_FATAL("failed to create texture array image");
    }

    /*--------------------------------------------------------------------------
     * 2. Аллоцируем память (ОДИН раз)
     *------------------------------------------------------------------------*/
    VkMemoryRequirements mem_req;
    vkGetImageMemoryRequirements(device, out_array->image, &mem_req);

    VkMemoryAllocateInfo alloc_info = {
        .sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,
        .allocationSize = mem_req.size,
        .memoryTypeIndex = findMemoryType(
            ctx->physicalDevice,
            mem_req.memoryTypeBits,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
        )
    };

    if (vkAllocateMemory(device, &alloc_info, NULL, &out_array->memory) != VK_SUCCESS) {
        LOG_FATAL("failed to allocate memory for texture array");
    }

    if (vkBindImageMemory(device, out_array->image, out_array->memory, 0) != VK_SUCCESS) {
        LOG_FATAL("failed to bind memory for texture array");
    }

    /*--------------------------------------------------------------------------
     * 3. Создаём VkImageView типа 2D_ARRAY (ОДИН)
     *------------------------------------------------------------------------*/
    VkImageViewCreateInfo view_info = {
        .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
        .image = out_array->image,
        .viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY,
        .format = format,
        .subresourceRange = {
            .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
            .baseMipLevel = 0,
            .levelCount = 1,
            .baseArrayLayer = 0,
            .layerCount = texture_count
        }
    };

    if (vkCreateImageView(device, &view_info, NULL, &out_array->image_view) != VK_SUCCESS) {
        LOG_FATAL("failed to create texture array image view");
    }

    /*--------------------------------------------------------------------------
     * 4. Создаём ОДИН sampler
     *------------------------------------------------------------------------*/
    VkSamplerCreateInfo sampler_info = {
        .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
        .magFilter = VK_FILTER_LINEAR,
        .minFilter = VK_FILTER_LINEAR,
        .addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,
        .anisotropyEnable = VK_FALSE,
        .maxAnisotropy = 1.0f,
        .borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
        .unnormalizedCoordinates = VK_FALSE,
        .compareEnable = VK_FALSE,
        .mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST,
        .minLod = 0.0f,
        .maxLod = 0.0f
    };

    if (vkCreateSampler(device, &sampler_info, NULL, &out_array->sampler) != VK_SUCCESS) {
        LOG_FATAL("failed to create sampler for texture array");
    }

    out_array->descriptor_set_layout = createDescriptorSetLayout(device);
    out_array->descriptor_set = allocateDescriptorSet(
        device,
        ctx->descriptorPool,
        out_array->descriptor_set_layout
    );

    updateDescriptorSet(
        device,
        out_array->descriptor_set,
        out_array->sampler,
        out_array->image_view
    );
}

VkDescriptorSetLayout createDescriptorSetLayout(VkDevice device) {
    VkDescriptorSetLayoutBinding binding = {
        .binding = 0,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .descriptorCount = 1,
        .stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT,
        .pImmutableSamplers = NULL
    };

    VkDescriptorSetLayoutCreateInfo layout_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .bindingCount = 1,
        .pBindings = &binding
    };

    VkDescriptorSetLayout layout;
    if (vkCreateDescriptorSetLayout(device, &layout_info, NULL, &layout) != VK_SUCCESS) {
        LOG_FATAL("failed to create descriptor set layout");
    }

    return layout;
}

VkDescriptorSet allocateDescriptorSet(
    VkDevice device,
    VkDescriptorPool descriptor_pool,
    VkDescriptorSetLayout layout
) {
    VkDescriptorSetAllocateInfo alloc_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool = descriptor_pool,
        .descriptorSetCount = 1,
        .pSetLayouts = &layout
    };

    VkDescriptorSet set;
    if (vkAllocateDescriptorSets(device, &alloc_info, &set) != VK_SUCCESS) {
        LOG_FATAL("failed to allocate texture descriptor set");
    }

    return set;
}

void updateDescriptorSet(
    VkDevice device,
    VkDescriptorSet descriptor_set,
    VkSampler sampler,
    VkImageView array_image_view
) {
    VkDescriptorImageInfo image_info = {
        .sampler = sampler,
        .imageView = array_image_view,
        .imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL
    };

    VkWriteDescriptorSet write = {
        .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet = descriptor_set,
        .dstBinding = 0,
        .dstArrayElement = 0,
        .descriptorCount = 1,
        .descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
        .pImageInfo = &image_info
    };

    vkUpdateDescriptorSets(device, 1, &write, 0, NULL);
}
