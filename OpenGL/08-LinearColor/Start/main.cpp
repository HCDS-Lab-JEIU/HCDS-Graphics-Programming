#include "room.h"

const char* fragment = R"(
// TODO: implement linear to sRGB conversion.

vec3 shade() {
    vec3 linear = (objectID == 0) ? vec3(0.18) : base;
    return linear;
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 8,
                     nullptr, fragment);
}
