#include "lab.h"

void setup(lab::Mesh& m) {
    const float vertices[] = {
    //   x      y        R  G  B
        -0.65f, -0.50f,  1, 0, 0,
         0.65f, -0.50f,  0, 1, 0,
         0.00f,  0.65f,  1, 1, 1
    };

    glGenVertexArrays(1, &m.vao);
    glBindVertexArray(m.vao);
    glGenBuffers(1, &m.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices),
                 vertices, GL_STATIC_DRAW);

    const GLsizei stride = 5 * sizeof(float);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                          stride, nullptr);
    glEnableVertexAttribArray(0);

    const auto offset = 2 * sizeof(float);
    const auto rgb = reinterpret_cast<const void*>(offset);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                          stride, rgb);
    glEnableVertexAttribArray(1);
}

void draw(const lab::Mesh& m, float) {
    if (m.vao) glDrawArrays(GL_TRIANGLES, 0, 3);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"OpenGL 02 - RGB",
                    lab::triangleVS, setup, draw);
}
