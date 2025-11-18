#version 450

// Input vertex position (location = 0)
layout(location = 0) in vec2 inPosition;

// Input color (optional, can be removed)
layout(location = 1) in vec3 inColor;

// Pass color to fragment shader
layout(location = 0) out vec3 fragColor;

void main() {
    // Pass color to fragment shader
    fragColor = inColor;

    // Convert 2D position to 4D homogeneous clip space
    gl_Position = vec4(inPosition, 0.0, 1.0);
}
