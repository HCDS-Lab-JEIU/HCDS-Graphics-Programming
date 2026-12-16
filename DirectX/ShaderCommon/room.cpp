#include "room.h"
#include "geometry.h"
#include <DirectXMath.h>
#include <array>
#include <cstring>
#include <string>

namespace shader {
namespace {

// A complete HLSL shader consists of this shared text and the code in main.cpp.
constexpr char prelude[] = R"(
cbuffer Object : register(b0) {
    column_major float4x4 mvp;
    column_major float4x4 model;
    column_major float4x4 normalMatrix;
    float4 tint;
    uint objectId;
};
struct Input {
    float3 pos : POSITION;
    float shade : COLOR;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};
struct Varying {
    float4 position : SV_Position;
    float3 color : COLOR;
    float2 uv : TEXCOORD0;
    float3 normal : NORMAL;
};
Varying project(Input i) {
    Varying o;
    o.position = mul(mvp, float4(i.pos, 1));
    o.color = i.shade * tint.rgb;
    o.uv = 0;
    o.normal = 0;
    return o;
}
)";
constexpr char standardVertex[] = R"(
Varying main(Input i) {
    Varying o = project(i);
    o.uv = i.uv;
    o.normal = mul((float3x3)normalMatrix, i.normal);
    return o;
}
)";

struct Vertex {
    float x, y, z, shade;
    float u, v;
    float nx, ny, nz;
};
static_assert(sizeof(Vertex) == 36);

void bindMesh(lab::Frame& f, const char* vertex, const char* pixel) {
    const std::string vs = std::string(prelude) + vertex;
    const std::string ps = std::string(prelude) + pixel;
    auto code = lab::program(f, vs.c_str(), ps.c_str());
    D3D11_INPUT_ELEMENT_DESC fields[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR",    0, DXGI_FORMAT_R32_FLOAT,       0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,    0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };
    ComPtr<ID3D11InputLayout> layout;
    lab::check(f.device->CreateInputLayout(fields, 4, code->GetBufferPointer(),
                                         code->GetBufferSize(), &layout), "input layout");
    f.context->IASetInputLayout(layout.Get());

    constexpr float uv[4][2]{{0,0},{1,0},{1,1},{0,1}};
    constexpr float normals[6][3]{
        {0,0,1},{1,0,0},{0,1,0},{0,0,-1},{-1,0,0},{0,-1,0}
    };
    Vertex vertices[24]{};
    for (int i=0; i<24; ++i) {
        const auto& p = scene::roomCube[i];
        const auto& t = uv[i%4];
        const auto& n = normals[i/4];
        vertices[i] = {p.x,p.y,p.z,p.r,t[0],t[1],n[0],n[1],n[2]};
    }
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(vertices);
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    D3D11_SUBRESOURCE_DATA data{};
    data.pSysMem = vertices;
    ComPtr<ID3D11Buffer> buffer;
    lab::check(f.device->CreateBuffer(&desc, &data, &buffer), "vertex buffer");
    UINT stride = sizeof(Vertex), offset = 0;
    f.context->IASetVertexBuffers(0, 1, buffer.GetAddressOf(), &stride, &offset);
    lab::bindIndices(f, 36);
}

// HLSL constant buffers occupy full 16-byte registers. The final three
// integers are padding after the object index.
struct Constants {
    scene::Mat4 mvp, model, normalMatrix;
    float tint[4];
    UINT objectId;
    UINT padding[3];
};
static_assert(sizeof(Constants) == 224);

scene::Mat4 inverseTranspose(const scene::Mat4& m) {
    // scene::Mat4 is column-major. Loading the same bytes into a row-major
    // XMFLOAT4X4 reads M^T. The result is stored with the reverse convention.
    using namespace DirectX;
    XMFLOAT4X4 temp;
    std::memcpy(&temp, m.m, sizeof(temp));
    XMMATRIX mat = XMLoadFloat4x4(&temp);
    XMStoreFloat4x4(&temp, XMMatrixTranspose(XMMatrixInverse(nullptr, mat)));
    scene::Mat4 result;
    std::memcpy(result.m, &temp, sizeof(temp));
    return result;
}

} // namespace

void room(lab::Frame& f, int lesson, const char* pixel, const char* vertex) {
    bindMesh(f, vertex ? vertex : standardVertex, pixel);
    // lab::run clears the depth buffer to one. A null state selects the
    // Direct3D 11 default: depth enabled, writes enabled, comparison LESS.
    f.context->OMSetDepthStencilState(nullptr, 0);
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = sizeof(Constants);
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    ComPtr<ID3D11Buffer> buffer;
    lab::check(f.device->CreateBuffer(&desc, nullptr, &buffer), "object constants");
    f.context->VSSetConstantBuffers(0, 1, buffer.GetAddressOf());
    f.context->PSSetConstantBuffers(0, 1, buffer.GetAddressOf());

    auto objects = scene::room();
    if (lesson == 7) {
        // Rotate first, then stretch on world axes to expose normal errors.
        objects[6].model = scene::translate(-.43f, -.96f, .76f)
                         * scene::scale(.96f, .83f, .42f) * scene::rotateY(-.60f);
    }
    auto vp = scene::projection(f.aspect, true) * scene::view();
    for (UINT id=0; id<objects.size(); ++id) {
        const auto& obj = objects[id];
        Constants c{};
        c.mvp = vp * obj.model;
        c.model = obj.model;
        c.normalMatrix = inverseTranspose(c.model);
        std::memcpy(c.tint, obj.tint, sizeof(c.tint));
        c.objectId = id;
        f.context->UpdateSubresource(buffer.Get(), 0, nullptr, &c, 0, 0);
        f.context->DrawIndexed(36, 0, 0);
    }
}

void checker(lab::Frame& f, const D3D11_SAMPLER_DESC& sampler) {
    constexpr UINT side = 128;
    using Texel = std::array<unsigned char,4>;
    std::array<Texel,side*side> pixels{};
    for (UINT y=0; y<side; ++y)
        for (UINT x=0; x<side; ++x)
            pixels[y*side+x] = ((x/64 + y/64) % 2 == 0)
                ? Texel{230,237,246,255} : Texel{28,53,89,255};

    D3D11_TEXTURE2D_DESC td{};
    td.Width = td.Height = side;
    td.MipLevels = 0; // Full chain down to 1 x 1.
    td.ArraySize = td.SampleDesc.Count = 1;
    td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
    td.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11Texture2D> texture;
    lab::check(f.device->CreateTexture2D(&td, nullptr, &texture), "texture");
    f.context->UpdateSubresource(texture.Get(), 0, nullptr, pixels.data(),
                                 side * sizeof(Texel), 0);
    ComPtr<ID3D11ShaderResourceView> view;
    lab::check(f.device->CreateShaderResourceView(texture.Get(), nullptr, &view), "texture view");
    f.context->GenerateMips(view.Get());
    f.context->PSSetShaderResources(0, 1, view.GetAddressOf()); // t0

    auto desc = sampler;
    desc.MaxAnisotropy = 1;
    desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    ComPtr<ID3D11SamplerState> state;
    lab::check(f.device->CreateSamplerState(&desc, &state), "sampler");
    f.context->PSSetSamplers(0, 1, state.GetAddressOf()); // s0
}

} // namespace shader
