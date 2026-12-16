#include "lab.h"

void setup(lab::Mesh& m) {
    const float vertices[] = {
    //   x      y        R  G  B
        -0.65f, -0.50f,  1, 0, 0,
         0.65f, -0.50f,  0, 1, 0,
         0.00f,  0.65f,  0, 0, 1
    };

    // TODO 1: create VAO + VBO, upload vertices.
    // TODO 2: position (location 0, two floats).
    // TODO 3: color (location 1, three floats).
}

void draw(const lab::Mesh& m, float) {
    if (m.vao) glDrawArrays(GL_TRIANGLES, 0, 3);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"OpenGL 02 - RGB",
                    lab::triangleVS, setup, draw);
}
