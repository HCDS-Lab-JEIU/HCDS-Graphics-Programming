#include "room.h"

const char* pixel = R"(
float toSRGB(float x) {
    x = saturate(x);
    if (x <= 0.0031308) return 12.92 * x;
    return 1.055 * pow(x, 1.0 / 2.4) - 0.055;
}

float3 encode(float3 c) {
    return float3(toSRGB(c.r), toSRGB(c.g), toSRGB(c.b));
}

float4 main(Varying i) : SV_Target {
    float3 rgb = i.color;
    if (objectId == 0) rgb = 0.18;
    return float4(encode(encode(rgb)), 1);
}
)";

void draw(lab::Frame& frame) {
    shader::room(frame, 8, pixel);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"08 - sRGB", draw);
}
