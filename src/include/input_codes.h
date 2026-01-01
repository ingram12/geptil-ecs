#pragma once

typedef enum InputKey {
    KEY_UNKNOWN = 0,

    /* letters */
    KEY_A, KEY_B, KEY_C, KEY_D, KEY_E, KEY_F,
    KEY_G, KEY_H, KEY_I, KEY_J, KEY_K, KEY_L,
    KEY_M, KEY_N, KEY_O, KEY_P, KEY_Q, KEY_R,
    KEY_S, KEY_T, KEY_U, KEY_V, KEY_W, KEY_X,
    KEY_Y, KEY_Z,

    /* numbers (top row) */
    KEY_0, KEY_1, KEY_2, KEY_3, KEY_4,
    KEY_5, KEY_6, KEY_7, KEY_8, KEY_9,

    /* function keys */
    KEY_F1,  KEY_F2,  KEY_F3,  KEY_F4,
    KEY_F5,  KEY_F6,  KEY_F7,  KEY_F8,
    KEY_F9,  KEY_F10, KEY_F11, KEY_F12,
    KEY_F13, KEY_F14, KEY_F15,
    KEY_F16, KEY_F17, KEY_F18,
    KEY_F19, KEY_F20, KEY_F21,
    KEY_F22, KEY_F23, KEY_F24,

    /* modifiers */
    KEY_LSHIFT,
    KEY_RSHIFT,
    KEY_LCTRL,
    KEY_RCTRL,
    KEY_LALT,
    KEY_RALT,
    KEY_LSUPER,   /* Win / Cmd */
    KEY_RSUPER,

    /* navigation */
    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,

    KEY_PAGE_UP,
    KEY_PAGE_DOWN,
    KEY_HOME,
    KEY_END,

    /* editing */
    KEY_ESCAPE,
    KEY_ENTER,
    KEY_TAB,
    KEY_BACKSPACE,
    KEY_INSERT,
    KEY_DELETE,

    /* symbols */
    KEY_MINUS,        // -
    KEY_EQUAL,        // =
    KEY_LEFT_BRACKET, // [
    KEY_RIGHT_BRACKET,// ]
    KEY_BACKSLASH,    // '\'
    KEY_SEMICOLON,    // ;
    KEY_APOSTROPHE,   // '
    KEY_GRAVE,        // `
    KEY_COMMA,        // ,
    KEY_PERIOD,      // .
    KEY_SLASH,        // /

    /* space */
    KEY_SPACE,

    /* numpad */
    KEY_NUM_0,
    KEY_NUM_1,
    KEY_NUM_2,
    KEY_NUM_3,
    KEY_NUM_4,
    KEY_NUM_5,
    KEY_NUM_6,
    KEY_NUM_7,
    KEY_NUM_8,
    KEY_NUM_9,

    KEY_NUM_ADD,
    KEY_NUM_SUBTRACT,
    KEY_NUM_MULTIPLY,
    KEY_NUM_DIVIDE,
    KEY_NUM_DECIMAL,
    KEY_NUM_ENTER,
    KEY_NUM_EQUAL,

    /* locks */
    KEY_CAPS_LOCK,
    KEY_SCROLL_LOCK,
    KEY_NUM_LOCK,

    /* print / system */
    KEY_PRINT_SCREEN,
    KEY_PAUSE,
    KEY_MENU,

    KEY_COUNT
} InputKey;

typedef enum MouseButton {
    MOUSE_LEFT = 0,
    MOUSE_RIGHT,
    MOUSE_MIDDLE,
    MOUSE_X1,
    MOUSE_X2,
    MOUSE_X3,
    MOUSE_X4,
    MOUSE_X5,

    MOUSE_BUTTON_COUNT
} MouseButton;
