#include "lab.h"

void draw(lab::Frame& frame) {
    const float positions[] = {
        -0.65f, -0.50f,
         0.65f, -0.50f,
         0.00f,  0.65f
    };

    const char* pixel = R"(
float4 main() : SV_Target {
    return float4(0.08, 0.65, 1.0, 1.0);
}
)";

    lab::triangle(frame, positions, pixel);
    auto* context = frame.context;
    context->Draw(3, 0);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"01 - Triangle", draw);
}
