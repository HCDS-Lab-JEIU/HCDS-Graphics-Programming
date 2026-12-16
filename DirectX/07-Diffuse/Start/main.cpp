#include "room.h"

const char* vertex = R"(
Varying main(Input i) {
    Varying o = project(i);
    o.normal = i.normal;
    return o;
}
)";

const char* pixel = R"(
float4 main(Varying i) : SV_Target {
    return float4(tint.rgb, 1);
}
)";

void draw(lab::Frame& frame) {
    shader::room(frame, 7, pixel, vertex);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"07 - Diffuse", draw);
}
