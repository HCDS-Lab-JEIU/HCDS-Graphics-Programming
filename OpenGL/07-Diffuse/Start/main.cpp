#include "room.h"

const char* vertex = R"(
void send() {
    // TODO: transform the normal into world space.
}
)";

const char* fragment = R"(
vec3 shade() {
    return tint.rgb;
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 7,
                     vertex, fragment);
}
