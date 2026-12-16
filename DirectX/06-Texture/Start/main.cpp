#include "room.h"

const char* pixel = R"(
float4 main(Varying i) : SV_Target {
    return float4(i.color, 1);
}
)";

void draw(lab::Frame& frame) {
    // TODO: bind texture t0 and sampler s0.
    shader::room(frame, 6, pixel);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"06 - Texture", draw);
}
