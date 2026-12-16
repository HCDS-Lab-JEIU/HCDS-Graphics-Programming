#include "room.h"

const char* vertex = R"(
void send() {
    mat3 M = mat3(model);
    mat3 normalMatrix = transpose(inverse(M));
    worldNormal = normalMatrix * aNormal;
}
)";

const char* fragment = R"(
vec3 shade() {
    if (objectID == 5) return vec3(1.0);
    vec3 N = normalize(worldNormal);
    vec3 L = normalize(vec3(-0.6, 0.8, 1.0));
    float diffuse = max(dot(N, L), 0.0);
    return tint.rgb * (0.18 + 0.82 * diffuse);
}
)";

int main(int argc, char** argv) {
    return room::run(argc, argv, 7,
                     vertex, fragment);
}
