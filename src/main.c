#include "include/ecs/component/components.gen.h"
#include "include/context.h"
#include "include/project.h"
#include "include/logger/logger.h"
#include "include/state_init.h"
#include "include/vulkan/vulkan_draw.h"
#include "include/ecs_tick.h"
#include "include/time/time.h"
#include "include/vulkan/vulkan_context.h"
#include <stdlib.h>
#include "../external/cglm/include/cglm/cglm.h"

void camera_build_view(
    const Geptil_Position* pos,
    const Geptil_Rotation* rot,
    mat4 out_view
) {
    mat4 rotation;
    mat4 translation;
    mat4 transform;

    // quaternion → mat4
    versor q = { rot->x, rot->y, rot->z, rot->w };
    glm_quat_mat4(q, rotation);

    // translation
    vec3 t = {
        (float)pos->x,
        (float)pos->y,
        (float)pos->z
    };
    glm_translate_make(translation, t);

    // transform = T * R
    glm_mat4_mul(translation, rotation, transform);

    // view = inverse(transform)
    glm_mat4_inv(transform, out_view);
}

void camera_build_projection(
    const Geptil_Camera* cam,
    mat4 out_proj
) {
    glm_perspective(
        cam->fov_y,     // radians!
        cam->aspect,
        cam->near,
        cam->far,
        out_proj
    );

    // Vulkan clip space fix (Y inverted)
    out_proj[1][1] *= -1.0f;
}


CameraUBO render_begin_frame(Geptil_Context* ctx) {
    Geptil_Archetype *a = ctx->ecs.archetypes;
    Geptil_Entity *e_camera = geptil_get_entity_by_id(&ctx->ecs, ctx->refs.main_camera);

    Geptil_Position *pos = &a[e_camera->archetype_index].positions[e_camera->archetype_entity_index];
    Geptil_Rotation *rot = &a[e_camera->archetype_index].rotations[e_camera->archetype_entity_index];
    Geptil_Camera *cam = &a[e_camera->archetype_index].cameras[e_camera->archetype_entity_index];

    mat4 view;
    mat4 proj;

    camera_build_view(pos, rot, view);
    camera_build_projection(cam, proj);

    CameraUBO ubo;
    glm_mat4_mul(proj, view, ubo.view_proj);

    return ubo;
}


int main(int argc, char **argv) {
    LOG_INFO("Starting %s version %s", PROJECT_NAME, PROJECT_VERSION);

    Geptil_Context ctx = {0};
    geptil_init_context(&ctx);

    geptil_world_init(&ctx);

    Geptil_VulkanContext *vk_ctx = &ctx.vulkan;
    while (!glfwWindowShouldClose(vk_ctx->window)) {
        glfwPollEvents();
        geptil_time_update(&ctx.time);
        geptil_ecs_tick(&ctx);

        CameraUBO camera_ubo = render_begin_frame(&ctx);

        updateCameraUBO(vk_ctx, &camera_ubo);
        draw_frame(vk_ctx);
    }

    return EXIT_SUCCESS;
}
