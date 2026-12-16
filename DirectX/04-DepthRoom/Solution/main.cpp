#include "geometry.h"

void draw(lab::Frame& frame) {
    auto* device = frame.device;
    auto* context = frame.context;
    lab::roomMesh(frame);

    D3D11_DEPTH_STENCIL_DESC depth{};
    depth.DepthEnable = TRUE;
    depth.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depth.DepthFunc = D3D11_COMPARISON_LESS;
    ComPtr<ID3D11DepthStencilState> state;
    lab::check(device->CreateDepthStencilState(
        &depth, &state), "depth test");
    context->OMSetDepthStencilState(state.Get(), 0);

    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(lab::Constants);
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    ComPtr<ID3D11Buffer> buffer;
    lab::check(device->CreateBuffer(
        &desc, nullptr, &buffer), "constant buffer");
    context->VSSetConstantBuffers(
        0, 1, buffer.GetAddressOf());

    const bool reverse = false;
    auto view = scene::view();
    auto proj = scene::projection(frame.aspect, true);
    for (const auto& obj : scene::room(reverse)) {
        auto mvp = proj * view * obj.model;
        lab::Constants values(mvp, obj.tint);
        context->UpdateSubresource(
            buffer.Get(), 0, nullptr, &values, 0, 0);
        context->DrawIndexed(36, 0, 0);
    }
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"04 - Room", draw);
}
