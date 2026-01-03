#include "camera.h"
#include "../include/logger/logger.h"
#define CGLM_DEFINE
#include "../../external/cglm/include/cglm/cglm.h"

#define CAMERA_MOVE_SPEED  5.0f
#define CAMERA_MOUSE_SENS  0.0025f
#define CAMERA_PITCH_LIMIT 1.55f   // ~89°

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
    Geptil_Camera   *cam = &a[e_camera->archetype_index].cameras[e_camera->archetype_entity_index];

    f32 dt = ctx->time.real_dt;
    if (dt <= 0.0f) return;

    // --- MOUSE ROTATION (smooth) ---
    if (in->mouse_captured) {
        float mouse_alpha = 0.2f;
        cam->smoothed_dx = cam->smoothed_dx * (1.0f - mouse_alpha) + in->mouse_dx * mouse_alpha;
        cam->smoothed_dy = cam->smoothed_dy * (1.0f - mouse_alpha) + in->mouse_dy * mouse_alpha;

        float yaw   = -cam->smoothed_dx * CAMERA_MOUSE_SENS;
        float pitch = -cam->smoothed_dy * CAMERA_MOUSE_SENS;

        versor q = { rot->x, rot->y, rot->z, rot->w };

        versor q_yaw, q_pitch;
        glm_quatv(q_yaw, yaw,   (vec3){0,1,0});
        glm_quatv(q_pitch, pitch, (vec3){1,0,0});

        glm_quat_mul(q_yaw, q, q);
        glm_quat_mul(q, q_pitch, q);
        glm_quat_normalize(q);

        rot->x = q[0];
        rot->y = q[1];
        rot->z = q[2];
        rot->w = q[3];
    }

    // --- MOVEMENT DIRECTIONS ---
    versor q = { rot->x, rot->y, rot->z, rot->w };
    vec3 forward, right;
    glm_quat_rotatev(q, (vec3){0,0,-1}, forward);
    glm_quat_rotatev(q, (vec3){1,0,0}, right);

    vec3 move = {0};
    if (in->key_down[GLFW_KEY_W]) glm_vec3_add(move, forward, move);
    if (in->key_down[GLFW_KEY_S]) glm_vec3_sub(move, forward, move);
    if (in->key_down[GLFW_KEY_D]) glm_vec3_add(move, right,   move);
    if (in->key_down[GLFW_KEY_A]) glm_vec3_sub(move, right,   move);

    // --- Target velocity (smooth acceleration) ---
    vec3 vel_target = {0};
    float len = glm_vec3_norm(move);
    if (len > 0.0f) glm_vec3_scale(move, CAMERA_MOVE_SPEED / len, vel_target);

    // velocity += (target - velocity) * alpha
    vec3 delta_vel;
    glm_vec3_sub(vel_target, cam->velocity, delta_vel);
    float accel = 10.0f;
    glm_vec3_scale(delta_vel, dt * accel, delta_vel);
    glm_vec3_add(cam->velocity, delta_vel, cam->velocity);

    // --- Update position ---
    vec3 delta_move;
    glm_vec3_scale(cam->velocity, dt, delta_move);
    pos->x += (f64)delta_move[0];
    pos->y += (f64)delta_move[1];
    pos->z += (f64)delta_move[2];

    // --- Reset mouse delta ---
    in->mouse_dx = 0.0f;
    in->mouse_dy = 0.0f;

    LOG_INFO("Camera Position: (%.2f, %.2f, %.2f)", pos->x, pos->y, pos->z);
    LOG_INFO("Camera Rotation: (x:%.3f, y:%.3f, z:%.3f, w:%.3f)", rot->x, rot->y, rot->z, rot->w);
}
