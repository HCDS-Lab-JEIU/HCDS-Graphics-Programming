#include "room.h"

const char* pixel = R"(
Texture2D tiles : register(t0);
SamplerState wrap : register(s0);

float4 main(Varying i) : SV_Target {
    if (objectId != 1) return float4(i.color, 1);
    float2 uv = i.uv * float2(48, 32);
    return tiles.Sample(wrap, uv);
}
)";

void draw(lab::Frame& frame) {
    D3D11_SAMPLER_DESC sampler{};
    sampler.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.MaxLOD = D3D11_FLOAT32_MAX;
    shader::checker(frame, sampler);
    shader::room(frame, 6, pixel);
}

int main(int argc, char** argv) {
    return lab::run(argc, argv, L"06 - Texture", draw);
}
