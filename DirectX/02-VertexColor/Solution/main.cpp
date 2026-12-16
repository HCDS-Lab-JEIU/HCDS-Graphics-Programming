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
    desc.ByteWidth = sizeof(vertices);
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = vertices;
    ComPtr<ID3D11Buffer> buffer;
    lab::check(device->CreateBuffer(
        &desc, &data, &buffer), "vertex buffer");

    D3D11_INPUT_ELEMENT_DESC fields[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT,
         0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT,
         0, 8, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };
    ComPtr<ID3D11InputLayout> layout;
    lab::check(device->CreateInputLayout(
        fields, 2, vs->GetBufferPointer(),
        vs->GetBufferSize(), &layout), "input layout");
    context->IASetInputLayout(layout.Get());

    UINT stride = 5 * sizeof(float);
    UINT offset = 0;
    context->IASetVertexBuffers(
        0, 1, buffer.GetAddressOf(), &stride, &offset);
    context->Draw(3, 0);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"02 - Vertex Color", draw);
}
