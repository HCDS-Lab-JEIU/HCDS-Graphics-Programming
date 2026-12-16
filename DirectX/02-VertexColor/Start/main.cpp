#include "lab.h"

void draw(lab::Frame& frame) {
    auto* device = frame.device;
    auto* context = frame.context;
    const float vertices[] = {
        // x      y      r  g  b
        -0.65f, -0.50f,  1, 0, 0,
         0.65f, -0.50f,  0, 1, 0,
         0.00f,  0.65f,  0, 0, 1
    };
    auto vs = lab::colorShaders(frame);

    D3D11_BUFFER_DESC desc{};
    // TODO 1: vertex buffer size, binding, source
    ComPtr<ID3D11Buffer> buffer;
    // TODO 2: CreateBuffer

    // TODO 3: POSITION and COLOR descriptors
    ComPtr<ID3D11InputLayout> layout;
    // TODO 4: CreateInputLayout, IASetInputLayout

    // TODO 5: stride, offset, IASetVertexBuffers, Draw
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"02 - Vertex Color", draw);
}
