#include "geometry.h"

void draw(lab::Frame& frame) {
    auto* device = frame.device;
    auto* context = frame.context;
    lab::roomMesh(frame);

    D3D11_DEPTH_STENCIL_DESC depth{};
    depth.DepthEnable = FALSE;
    depth.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depth.DepthFunc = D3D11_COMPARISON_LESS;
    ComPtr<ID3D11DepthStencilState> state;
    lab::check(device->CreateDepthStencilState(
        &depth, &state), "depth test");
    context->OMSetDepthStencilState(state.Get(), 0);

    // TODO: bind b0, then update P * V * M per object.
    lab::previewRoom(frame);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"04 - Room", draw);
}
