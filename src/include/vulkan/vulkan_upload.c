#include <string.h>
#include "vulkan_upload.h"

void geptil_update_camera_ubo(Geptil_VulkanContext* ctx, CameraUBO* ubo) {
    memcpy(
        ctx->cameraUniformBuffersMapped[ctx->currentFrame],
        ubo,
        sizeof(CameraUBO)
    );
}