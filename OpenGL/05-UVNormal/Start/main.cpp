#include "room.h"

const char* vertex = R"(
void send() {
    // TODO: pass the texture coordinates.
}
)";

const char* fragment = R"(
vec3 shade() {
    return base;
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 5,
                     vertex, fragment);
}
