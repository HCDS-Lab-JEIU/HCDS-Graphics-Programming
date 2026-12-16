#include "lab.h"
#include "scene.h"

void setup(lab::Mesh& m) {
    lab::vertices(m, scene::cube, sizeof(scene::cube));

    // TODO 1: bind and upload the EBO yourself.
    lab::indices(m, scene::indices,
                 sizeof(scene::indices));

    // TODO 2: cull back faces, keep CCW faces.
}

void draw(const lab::Mesh& m, float aspect) {
    const auto mvp = scene::cubeMVP(aspect, false);
    m.matrix("mvp", mvp.m);

    // TODO 3: draw all six faces.
    glDrawElements(GL_TRIANGLES, 6,
                   GL_UNSIGNED_SHORT, nullptr);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"OpenGL 03 - Cube",
                    lab::cubeVS, setup, draw);
}
