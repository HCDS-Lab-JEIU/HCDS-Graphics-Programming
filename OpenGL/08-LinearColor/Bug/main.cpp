#include "room.h"

const char* fragment = R"(
float encode(float x) {
    if (x <= 0.0031308) return 12.92 * x;
    return 1.055 * pow(x, 1.0 / 2.4) - 0.055;
}

vec3 srgb(vec3 v) {
    return vec3(encode(v.r), encode(v.g), encode(v.b));
}

vec3 shade() {
    vec3 linear = (objectID == 0) ? vec3(0.18) : base;
    return srgb(srgb(linear));
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 8,
                     nullptr, fragment);
}
