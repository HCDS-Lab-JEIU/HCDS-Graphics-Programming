#include "lab.h"

const char* const lab::triangleVS = R"(#version 330 core
layout(location = 0) in vec2 position;
layout(location = 1) in vec3 color;
out vec3 rgb;
void main() {
    gl_Position = vec4(position, 0.0, 1.0);
    rgb = color;
}
)";

const char* const lab::cubeVS = R"(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
uniform mat4 mvp;
out vec3 rgb;
void main() {
    gl_Position = mvp * vec4(position, 1.0);
    rgb = color;
}
)";

const char* const lab::roomVS = R"(#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 color;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec4 tint;
out vec3 rgb;
void main() {
    gl_Position = projection * view * model * vec4(position, 1.0);
    rgb = tint.rgb * color;
}
)";
