#include "input.h"

static void input_begin_frame(Geptil_InputState *in);
static void update_key(Geptil_InputState *in, i32 key, i32 glfw_state);
static void update_mouse_button(Geptil_InputState *in, i32 button, i32 glfw_state);

void geptil_system_input(Geptil_Context *ctx)
{
    GLFWwindow *window = ctx->vulkan.window;
    Geptil_Entity *entity = geptil_get_entity_by_id(&ctx->ecs, ctx->refs.input_state);
    Geptil_InputState *input_state = &ctx->ecs.archetypes[entity->archetype_index].inputstates[entity->archetype_entity_index];

    input_begin_frame(input_state);

     // Keyboard
    for (int key = GLFW_KEY_SPACE; key <= GLFW_KEY_LAST; key++) {
        update_key(input_state, key, glfwGetKey(window, key));
    }

    // Mouse buttons
    for (int btn = GLFW_MOUSE_BUTTON_1; btn <= GLFW_MOUSE_BUTTON_LAST; btn++) {
        update_mouse_button(input_state, btn, glfwGetMouseButton(window, btn));
    }

    // Mouse movement
    static f64 last_x, last_y;
    static u8 first = 1;

    if (!input_state->mouse_captured) {
        first = 1;
        input_state->mouse_dx = 0.0f;
        input_state->mouse_dy = 0.0f;
    } else {
        f64 x, y;
        glfwGetCursorPos(window, &x, &y);

        if (first) {
            last_x = x;
            last_y = y;
            first = 0;
        }

        input_state->mouse_dx = (f32)(x - last_x);
        input_state->mouse_dy = (f32)(y - last_y);

        last_x = x;
        last_y = y;
    }

    // --- Capture / release mouse ---
    if (input_state->mouse_pressed[GLFW_MOUSE_BUTTON_LEFT]) {
        input_state->mouse_captured = 1;
    }

    if (input_state->key_pressed[GLFW_KEY_ESCAPE]) {
        input_state->mouse_captured = 0;
    }

    glfwSetInputMode(
        window,
        GLFW_CURSOR,
        input_state->mouse_captured
            ? GLFW_CURSOR_DISABLED
            : GLFW_CURSOR_NORMAL
    );
}

static inline void input_begin_frame(Geptil_InputState *input_state)
{
    input_state->mouse_dx = 0.0f;
    input_state->mouse_dy = 0.0f;
    input_state->mouse_wheel = 0.0f;

    for (u32 i = 0; i < INPUT_MAX_KEYS; i++) {
        input_state->key_pressed[i]  = 0;
        input_state->key_released[i] = 0;
    }

    for (u32 i = 0; i < INPUT_MAX_MOUSE; i++) {
        input_state->mouse_pressed[i]  = 0;
        input_state->mouse_released[i] = 0;
    }
}

static inline void update_key(Geptil_InputState *input_state,i32 key,i32 glfw_state)
{
    if (key < 0 || key >= INPUT_MAX_KEYS) {
        return;
    }

    u8 was_down = input_state->key_down[key];
    u8 is_down  = (glfw_state == GLFW_PRESS || glfw_state == GLFW_REPEAT);

    input_state->key_down[key] = is_down;

    if (!was_down && is_down) {
        input_state->key_pressed[key] = 1;
    }

    if (was_down && !is_down) {
        input_state->key_released[key] = 1;
    }
}

static inline void update_mouse_button(Geptil_InputState *input_state,i32 button, i32 glfw_state)
{
    if (button < 0 || button >= INPUT_MAX_MOUSE) {
        return;
    }

    u8 was_down = input_state->mouse_down[button];
    u8 is_down  = (glfw_state == GLFW_PRESS);

    input_state->mouse_down[button] = is_down;

    if (!was_down && is_down) {
        input_state->mouse_pressed[button] = 1;
    }

    if (was_down && !is_down) {
        input_state->mouse_released[button] = 1;
    }
}
