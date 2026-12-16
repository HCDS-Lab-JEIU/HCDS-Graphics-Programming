#include "room.h"

const char* vertex = R"(
void send() {
    uv = aUV;
}
)";

const char* fragment = R"(
vec3 shade() {
    return vec3(uv.x, 1.0 - uv.y, 0.0);
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 5,
                     vertex, fragment);
}
