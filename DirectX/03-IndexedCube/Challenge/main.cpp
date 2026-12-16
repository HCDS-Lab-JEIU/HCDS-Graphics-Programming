#include "geometry.h"

void draw(lab::Frame& frame) {
    auto* device = frame.device;
    auto* context = frame.context;
    lab::cube(frame, scene::cubeMVP(frame.aspect, true));

    D3D11_RASTERIZER_DESC raster{};
    raster.FillMode = D3D11_FILL_SOLID;
    raster.CullMode = D3D11_CULL_BACK;
    raster.FrontCounterClockwise = FALSE;
    raster.DepthClipEnable = TRUE;
    ComPtr<ID3D11RasterizerState> state;
    lab::check(device->CreateRasterizerState(
        &raster, &state), "rasterizer");
    context->RSSetState(state.Get());

    D3D11_BUFFER_DESC desc{};
    desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    desc.ByteWidth = sizeof(scene::indices);
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = scene::indices;
    ComPtr<ID3D11Buffer> indices;
    lab::check(device->CreateBuffer(
        &desc, &data, &indices), "index buffer");
    context->IASetIndexBuffer(
        indices.Get(), DXGI_FORMAT_R16_UINT, 0);
    context->DrawIndexed(36, 0, 0);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"03 - Cube", draw);
}
