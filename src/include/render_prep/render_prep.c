#include "../ecs/component/components.gen.h"
#include "../context.h"
#include "../vulkan/vulkan_context.h"
#include "../vulkan/vulkan_draw.h"
#include <stdlib.h>
#include "../../../external/cglm/include/cglm/cglm.h"

static void camera_build_view(const Geptil_Position* pos, const Geptil_Rotation* rot, mat4 out_view);
static void camera_build_projection(const Geptil_Camera* cam, mat4 out_proj);

void geptil_render_prep(Geptil_Context* ctx) {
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

    geptil_update_camera_ubo(&ctx->vulkan, &ubo);
}

static void camera_build_view(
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

static void camera_build_projection(const Geptil_Camera* cam, mat4 out_proj) {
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
