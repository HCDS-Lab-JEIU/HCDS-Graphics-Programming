#include "room.h"

const char* pixel = R"(
float4 main(Varying i) : SV_Target {
    float3 rgb = i.color;
    if (objectId == 0) rgb = 0.18;
    return float4(rgb, 1);
}
)";

void draw(lab::Frame& frame) {
    shader::room(frame, 8, pixel);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"08 - sRGB", draw);
}
