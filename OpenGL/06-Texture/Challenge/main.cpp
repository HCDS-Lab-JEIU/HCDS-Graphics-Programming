#include "room.h"

void sampler() {
    const auto t = GL_TEXTURE_2D;
    glTexParameteri(t, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(t, GL_TEXTURE_WRAP_T, GL_REPEAT);
    room::generateMipmap(t);
    glTexParameteri(t, GL_TEXTURE_MIN_FILTER,
                    GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(t, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

const char* fragment = R"(
vec3 shade() {
    if (objectID != 1) return base;
    vec2 tiles = uv * vec2(24.0, 16.0);
    return texture(checker, tiles).rgb;
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 6,
                     nullptr, fragment, sampler);
}
