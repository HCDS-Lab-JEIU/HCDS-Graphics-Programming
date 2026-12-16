#include "room.h"

const char* vertex = R"(
void send() {
    mat3 M = mat3(model);
    worldNormal = transpose(inverse(M)) * aNormal;
}
)";

const char* fragment = R"(
vec3 shade() {
    vec3 N = normalize(worldNormal);
    return N * 0.5 + 0.5;
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 5,
                     vertex, fragment);
}
