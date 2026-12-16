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
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClear(GL_DEPTH_BUFFER_BIT);

    const auto v = scene::view();
    const auto p = scene::projection(aspect, false);
    glUniformMatrix4fv(m.uniform("view"),
                       1, GL_FALSE, v.m);
    glUniformMatrix4fv(m.uniform("projection"),
                       1, GL_FALSE, p.m);

    for (const auto& obj : scene::room(reverse)) {
        glUniformMatrix4fv(m.uniform("model"),
                           1, GL_FALSE, obj.model.m);
        glUniform4fv(m.uniform("tint"), 1, obj.tint);
        glDrawElements(GL_TRIANGLES, 36,
                       GL_UNSIGNED_SHORT, nullptr);
    }
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"OpenGL 04 - Room",
                    lab::roomVS, setup, draw);
}
