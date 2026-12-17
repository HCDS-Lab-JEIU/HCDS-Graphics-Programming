struct VertexInput
{
    float2 position : POSITION;
    float3 color    : COLOR0;
};

struct VertexOutput
{
    float4 position : SV_POSITION;
    float3 color    : COLOR0;
};

VertexOutput VSMain(VertexInput vertex)
{
    VertexOutput result;
    result.position = float4(vertex.position, 0.0, 1.0);
    result.color = vertex.color;
    return result;
}

float4 PSMain(VertexOutput pixel) : SV_TARGET
{
    return float4(pixel.color, 1.0);
}
