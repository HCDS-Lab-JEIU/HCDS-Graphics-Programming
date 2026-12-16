#include "lab.h"
#include "scene.h"

void setup(lab::Mesh& m) {
    lab::vertices(m, scene::roomCube,
                  sizeof(scene::roomCube));
    lab::indices(m, scene::indices,
                 sizeof(scene::indices));
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

void draw(const lab::Mesh& m, float aspect) {
    const bool reverse = false;
    // TODO 1: enable depth and clear it each frame.
    glDisable(GL_DEPTH_TEST);

    const auto v = scene::view();
    const auto p = scene::projection(aspect, false);
    // TODO 2: upload these two matrices directly.
    m.matrix("view", v.m);
    m.matrix("projection", p.m);

    for (const auto& obj : scene::room(reverse)) {
        // TODO 3: send a new model matrix per box.
        m.matrix("model", obj.model.m);
        glUniform4fv(m.uniform("tint"), 1, obj.tint);
        glDrawElements(GL_TRIANGLES, 36,
                       GL_UNSIGNED_SHORT, nullptr);
    }
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"OpenGL 04 - Room",
                    lab::roomVS, setup, draw);
}
