#include "lab.h"

int main(int argc, char** argv) {
    const float positions[] = {
        -0.65f, -0.50f,
         0.65f, -0.50f,
         0.35f,  0.65f
    };

    const char* fragment = R"(#version 330 core
out vec4 outColor;
void main() {
    outColor = vec4(0.08, 0.65, 1.0, 1.0);
}
)";

    return lab::run(argc, argv, positions, fragment, [] {
        glDrawArrays(GL_TRIANGLES, 0, 3);
    });
}
