#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec4 inColor;   // ← ВАЖНО: vec4

layout(location = 0) out vec3 fragColor;

layout(set = 0, binding = 0) uniform CameraUBO {
    mat4 view_proj;
} camera;

void main() {
    gl_Position = camera.view_proj * vec4(inPosition, 1.0);
    fragColor = inColor.rgb; // или передавай vec4, если хочешь
}

