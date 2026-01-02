#include "camera.h"
#include "../include/logger/logger.h"
#define CGLM_DEFINE
#include "../../external/cglm/include/cglm/cglm.h"

#define CAMERA_MOVE_SPEED  5.0f
#define CAMERA_MOUSE_SENS  0.0025f
#define CAMERA_PITCH_LIMIT 1.55f   // ~89°

static void camera_update_rotation(Geptil_Rotation *rot, Geptil_InputState *in);
static void camera_update_position(Geptil_Position *pos, Geptil_Rotation *rot, Geptil_InputState *in, f32 dt);

void geptil_system_camera(Geptil_Context *ctx)
{
    Geptil_Archetype *a = ctx->ecs.archetypes;

    Geptil_Entity *e_input  = geptil_get_entity_by_id(&ctx->ecs, ctx->refs.input_state);
    Geptil_Entity *e_camera = geptil_get_entity_by_id(&ctx->ecs, ctx->refs.main_camera);

    if (!e_input || !e_camera) {
        LOG_FATAL("Missing input or camera entity");
        return;
    }

    Geptil_InputState *in = &a[e_input->archetype_index].inputstates[e_input->archetype_entity_index];
    Geptil_Position *pos = &a[e_camera->archetype_index].positions[e_camera->archetype_entity_index];
    Geptil_Rotation *rot = &a[e_camera->archetype_index].rotations[e_camera->archetype_entity_index];

    f32 dt = ctx->time.real_dt;

    camera_update_rotation(rot, in);
    camera_update_position(pos, rot, in, dt);

    LOG_INFO("Camera Position: (%.2f, %.2f, %.2f)", pos->x, pos->y, pos->z);
    LOG_INFO("Camera Rotation: (x:%.3f, y:%.3f, z:%.3f, w:%.3f)", rot->x, rot->y, rot->z, rot->w);
}


static void camera_update_rotation(Geptil_Rotation *rot, Geptil_InputState *in)
{
    if (!in->mouse_captured) {
        return;
    }

    f32 yaw   = -in->mouse_dx * CAMERA_MOUSE_SENS;
    f32 pitch = -in->mouse_dy * CAMERA_MOUSE_SENS;

    versor q = { rot->x, rot->y, rot->z, rot->w };

    versor q_yaw;
    glm_quatv(q_yaw, yaw, (vec3){0.0f, 1.0f, 0.0f});

    versor q_pitch;
    glm_quatv(q_pitch, pitch, (vec3){1.0f, 0.0f, 0.0f});

    glm_quat_mul(q_yaw, q, q);
    glm_quat_mul(q, q_pitch, q);
    glm_quat_normalize(q);

    rot->x = q[0];
    rot->y = q[1];
    rot->z = q[2];
    rot->w = q[3];
}

static void camera_update_position(
    Geptil_Position *pos,
    Geptil_Rotation *rot,
    Geptil_InputState *in,
    f32 dt
) {
    versor q = { rot->x, rot->y, rot->z, rot->w };

    vec3 forward, right;
    glm_quat_rotatev(q, (vec3){0.0f, 0.0f, -1.0f}, forward);
    glm_quat_rotatev(q, (vec3){1.0f, 0.0f,  0.0f}, right);

    vec3 move = {0};

    if (in->key_down[GLFW_KEY_W]) glm_vec3_add(move, forward, move);
    if (in->key_down[GLFW_KEY_S]) glm_vec3_sub(move, forward, move);
    if (in->key_down[GLFW_KEY_D]) glm_vec3_add(move, right,   move);
    if (in->key_down[GLFW_KEY_A]) glm_vec3_sub(move, right,   move);

    if (glm_vec3_norm(move) > 0.0f) {
        glm_vec3_normalize(move);
        glm_vec3_scale(move, CAMERA_MOVE_SPEED * dt, move);

        pos->x += (f64)move[0];
        pos->y += (f64)move[1];
        pos->z += (f64)move[2];
    }
}
