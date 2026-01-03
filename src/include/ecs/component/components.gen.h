// AUTO-GENERATED FILE BY gen_components.py
#pragma once

#include <stdint.h>
#include "../../memory/arena.h"
#include "../../core_types.h"

#define COMPONENT_COUNT 4
#define COMPONENT_MASK_COUNT 1

#define INPUT_MAX_KEYS 512
#define INPUT_MAX_MOUSE 8

typedef struct Geptil_ComponentMask {
    uint64_t mask[COMPONENT_MASK_COUNT];
} Geptil_ComponentMask;

typedef enum {
    COMP_POSITION = 0,
    COMP_ROTATION = 1,
    COMP_CAMERA = 2,
    COMP_INPUTSTATE = 3,
} ComponentIndex;

typedef struct Geptil_Position {
    f64 x;
    f64 y;
    f64 z;
} Geptil_Position;

typedef struct Geptil_Rotation {
    f32 w;
    f32 x;
    f32 y;
    f32 z;
} Geptil_Rotation;

typedef struct Geptil_Camera {
    f32 fov_y;
    f32 near;
    f32 far;
    f32 aspect;
    u8 projection;
    f32 velocity[3];
    f32 smoothed_dx;
    f32 smoothed_dy;
} Geptil_Camera;

typedef struct Geptil_InputState {
    u8 key_down[INPUT_MAX_KEYS];
    u8 key_pressed[INPUT_MAX_KEYS];
    u8 key_released[INPUT_MAX_KEYS];
    u8 mouse_down[INPUT_MAX_MOUSE];
    u8 mouse_pressed[INPUT_MAX_MOUSE];
    u8 mouse_released[INPUT_MAX_MOUSE];
    f32 mouse_dx;
    f32 mouse_dy;
    f32 mouse_wheel;
    u8 has_focus;
    u8 mouse_captured;
} Geptil_InputState;

typedef struct Geptil_Archetype {
    u32 entity_count;
    u32 entity_capacity;

    u32 *entities;
    Geptil_Position *positions;
    Geptil_Rotation *rotations;
    Geptil_Camera *cameras;
    Geptil_InputState *inputstates;
} Geptil_Archetype;

void geptil_components_storage_init(Geptil_Arena *arena, Geptil_Archetype *arch, Geptil_ComponentMask component_mask, u32 capacity);
void geptil_archetype_grow_capacity(Geptil_Arena *arena, Geptil_Archetype *arch);
