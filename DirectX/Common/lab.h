#pragma once

#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

namespace lab {
// draw() runs on a cleared render target with a viewport and triangle-list topology.
struct Frame {
    ID3D11Device* device;
    ID3D11DeviceContext* context;
    float aspect;
};
using Draw = void (*)(Frame&);
int run(int argc, char** argv, const wchar_t* lesson, Draw draw);
void check(HRESULT status, const char* operation);

// Each function binds the shaders for its lesson. The vertex bytecode
// is also needed to validate the input layout.
ComPtr<ID3DBlob> program(Frame&, const char* vertex, const char* pixel);
void triangle(Frame&, const float (&positions)[6], const char* pixel);
ComPtr<ID3DBlob> colorShaders(Frame&);
} // namespace lab
