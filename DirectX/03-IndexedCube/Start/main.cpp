#include "geometry.h"

void draw(lab::Frame& frame) {
    auto* device = frame.device;
    auto* context = frame.context;
    lab::cube(frame, scene::cubeMVP(frame.aspect, true));

    D3D11_RASTERIZER_DESC raster{};
    raster.FillMode = D3D11_FILL_SOLID;
    raster.CullMode = D3D11_CULL_BACK;
    raster.FrontCounterClockwise = TRUE;
    raster.DepthClipEnable = TRUE;
    ComPtr<ID3D11RasterizerState> state;
    lab::check(device->CreateRasterizerState(
        &raster, &state), "rasterizer");
    context->RSSetState(state.Get());

    // TODO: replace the six-index preview buffer.
    lab::bindIndices(frame, 6);
    context->DrawIndexed(6, 0, 0);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"03 - Cube", draw);
}
