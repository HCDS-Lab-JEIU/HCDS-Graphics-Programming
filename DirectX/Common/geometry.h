#pragma once
#include "lab.h"
#include "scene.h"

namespace lab {
// Layout matches the HLSL b0 buffer below: 4 float4 columns, then one tint.
struct Constants {
    scene::Mat4 mvp;
    float tint[4];
    Constants(const scene::Mat4& matrix, const float* color)
        : mvp(matrix), tint{color[0], color[1], color[2], color[3]} {}
};
static_assert(sizeof(Constants) == 80);

inline void bindMesh(Frame& f, const scene::Vertex (&mesh)[24]) {
    const char* vertex = R"(
cbuffer Object : register(b0) {
    column_major float4x4 mvp;
    float4 tint;
};
struct Varying { float4 position : SV_Position; float3 color : COLOR; };
Varying main(float3 pos : POSITION, float3 rgb : COLOR) {
    Varying result;
    result.position = mul(mvp, float4(pos, 1));
    result.color = rgb * tint.rgb;
    return result;
}
)";
    const char* pixel = R"(
float4 main(float4 position : SV_Position, float3 color : COLOR) : SV_Target {
    return float4(color, 1);
}
)";
    auto vs = program(f, vertex, pixel);
    D3D11_INPUT_ELEMENT_DESC fields[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR",    0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };
    ComPtr<ID3D11InputLayout> layout;
    check(f.device->CreateInputLayout(fields, 2, vs->GetBufferPointer(),
                                     vs->GetBufferSize(), &layout), "mesh input layout");
    f.context->IASetInputLayout(layout.Get());

    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(mesh);
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = mesh;
    ComPtr<ID3D11Buffer> vertices;
    check(f.device->CreateBuffer(&desc, &data, &vertices), "mesh vertices");
    UINT stride = sizeof(scene::Vertex), offset = 0;
    f.context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
}

// Starter helper. In lesson 03 the student creates the index buffer instead.
inline void bindIndices(Frame& f, UINT count) {
    if (count == 0 || count > 36) check(E_INVALIDARG, "cube index count");
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = count * UINT(sizeof(scene::indices[0]));
    desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = scene::indices;
    ComPtr<ID3D11Buffer> indices;
    check(f.device->CreateBuffer(&desc, &data, &indices), "mesh indices");
    f.context->IASetIndexBuffer(indices.Get(), DXGI_FORMAT_R16_UINT, 0);
}

inline ComPtr<ID3D11Buffer> bindConstants(Frame& f) {
    ComPtr<ID3D11Buffer> buffer;
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(Constants);
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    check(f.device->CreateBuffer(&desc, nullptr, &buffer), "object constants");
    f.context->VSSetConstantBuffers(0, 1, buffer.GetAddressOf());
    return buffer;
}

inline void cube(Frame& f, const scene::Mat4& mvp) {
    bindMesh(f, scene::cube);
    auto buffer = bindConstants(f);
    const float white[] = {1,1,1,1};
    Constants values(mvp, white);
    f.context->UpdateSubresource(buffer.Get(), 0, nullptr, &values, 0, 0);
}

inline void roomMesh(Frame& f) {
    bindMesh(f, scene::roomCube);
    bindIndices(f, 36);
}

// Starter helper. Lesson 04 replaces it with student-owned constants.
inline void previewRoom(Frame& f) {
    auto buffer = bindConstants(f);
    const auto vp = scene::projection(f.aspect, true) * scene::view();
    for (const auto& obj : scene::room()) {
        Constants values(vp * obj.model, obj.tint);
        f.context->UpdateSubresource(buffer.Get(), 0, nullptr, &values, 0, 0);
        f.context->DrawIndexed(36, 0, 0);
    }
}
} // namespace lab
