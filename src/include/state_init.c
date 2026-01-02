#include "state_init.h"
#include "ecs/archetype/archetype_init.h"
#include "ecs/component/components.gen.h"
#include "ecs/ecs.h"
#include "ecs/entity/entity_init.h"


void camera_init(Geptil_Context *ctx);
void input_state_init(Geptil_Context *ctx);

void geptil_world_init(Geptil_Context *ctx) {
    camera_init(ctx);
    input_state_init(ctx);
}

void camera_init(Geptil_Context *ctx) {
    const ComponentIndex components[] = {COMP_POSITION, COMP_ROTATION, COMP_CAMERA};
    Geptil_ComponentMask component_mask = geptil_build_component_mask(components, sizeof(components) / sizeof(components[0]));
    u32 archetype_id = geptil_archetype_init(ctx, component_mask);
    Geptil_Archetype *archetype = geptil_get_archetype_by_id(&ctx->ecs, archetype_id);
    Geptil_EntityId entity_id = geptil_entity_init(ctx, archetype_id, 0);
    Geptil_Entity* entity = geptil_get_entity_by_id(&ctx->ecs, entity_id);

    Geptil_Position *pos = &archetype->positions[entity->archetype_entity_index];
    pos->x = 0.0;
    pos->y = 0.0;
    pos->z = 0.0;

    Geptil_Rotation *rot = &archetype->rotations[entity->archetype_entity_index];
    rot->w = 1.0;
    rot->x = 0.0;
    rot->y = 0.0;
    rot->z = 0.0;

    Geptil_Camera *cam = &archetype->cameras[entity->archetype_entity_index];
    cam->fov_y = 60.0f * (3.14159265f / 180.0f); // 60° in radians
    cam->near = 0.1f;
    cam->far = 1000.0f;
    cam->aspect = 16.0f / 9.0f;
    cam->projection = 0; // Perspective

    ctx->refs.main_camera = entity_id;
}

void input_state_init(Geptil_Context *ctx) {
    const ComponentIndex components[] = {COMP_INPUTSTATE};
    Geptil_ComponentMask component_mask = geptil_build_component_mask(components, sizeof(components) / sizeof(components[0]));
    u32 archetype_id = geptil_archetype_init(ctx, component_mask);
    Geptil_EntityId entity_id = geptil_entity_init(ctx, archetype_id, 0);
    Geptil_Entity* entity = geptil_get_entity_by_id(&ctx->ecs, entity_id);
    Geptil_Archetype *archetype = geptil_get_archetype_by_id(&ctx->ecs, archetype_id);

    Geptil_InputState *input_state = &archetype->inputstates[entity->archetype_entity_index];
    input_state->has_focus = 1;
    input_state->mouse_captured = 0;
    input_state->mouse_dx = 0.0f;
    input_state->mouse_dy = 0.0f;
    input_state->mouse_wheel = 0.0f;

    for (u32 i = 0; i < INPUT_MAX_KEYS; i++) {
        input_state->key_down[i] = 0;
        input_state->key_pressed[i] = 0;
        input_state->key_released[i] = 0;
    }

    for (u32 i = 0; i < INPUT_MAX_MOUSE; i++) {
        input_state->mouse_down[i] = 0;
        input_state->mouse_pressed[i] = 0;
        input_state->mouse_released[i] = 0;
    }

    ctx->refs.input_state = entity_id;
}
