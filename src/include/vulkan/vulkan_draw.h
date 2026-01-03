#pragma once

#include "vulkan_context.h"

void geptil_draw_frame(Geptil_VulkanContext* ctx);
void geptil_update_camera_ubo(Geptil_VulkanContext* ctx, CameraUBO* ubo);
