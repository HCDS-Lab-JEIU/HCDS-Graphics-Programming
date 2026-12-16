#include "room.h"

void sampler() {
    // TODO: set wrapping and filtering.
}

const char* fragment = R"(
vec3 shade() {
    return base;
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 6,
                     nullptr, fragment, sampler);
}
