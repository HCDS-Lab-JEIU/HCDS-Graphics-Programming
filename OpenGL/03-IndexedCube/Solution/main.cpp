#include "lab.h"
#include "scene.h"

void setup(lab::Mesh& m) {
    lab::vertices(m, scene::cube, sizeof(scene::cube));

    glGenBuffers(1, &m.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 sizeof(scene::indices),
                 scene::indices, GL_STATIC_DRAW);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

void draw(const lab::Mesh& m, float aspect) {
    const auto mvp = scene::cubeMVP(aspect, false);
    m.matrix("mvp", mvp.m);

    glDrawElements(GL_TRIANGLES, 36,
                   GL_UNSIGNED_SHORT, nullptr);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"OpenGL 03 - Cube",
                    lab::cubeVS, setup, draw);
}
