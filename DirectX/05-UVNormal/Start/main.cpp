#include "room.h"

const char* vertex = R"(
Varying main(Input i) {
    Varying o = project(i);
    o.uv = float2(0, 0);
    o.normal = mul((float3x3)normalMatrix, i.normal);
    return o;
}
)";

const char* pixel = R"(
float4 main(Varying i) : SV_Target {
    return float4(i.color, 1);
}
)";

void draw(lab::Frame& frame) {
    shader::room(frame, 5, pixel, vertex);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"05 - UV + N", draw);
}
