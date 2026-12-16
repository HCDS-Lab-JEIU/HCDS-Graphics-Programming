#include "room.h"

const char* vertex = R"(
Varying main(Input i) {
    Varying o = project(i);
    o.normal = mul((float3x3)normalMatrix, i.normal);
    return o;
}
)";

const char* pixel = R"(
float4 main(Varying i) : SV_Target {
    if (objectId == 5) return float4(1, 1, 1, 1);
    float3 N = normalize(i.normal);
    float3 L = normalize(float3(-0.6, 0.8, 1.0));
    float diffuse = max(dot(N, L), 0.0);
    float3 rgb = tint.rgb * (0.18 + 0.82 * diffuse);
    return float4(rgb, 1);
}
)";

void draw(lab::Frame& frame) {
    shader::room(frame, 7, pixel, vertex);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"07 - Diffuse", draw);
}
