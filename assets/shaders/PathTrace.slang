#include "RayIntersect.slang"

RWTexture2D<float4> Canvas : register(u0, space1);

cbuffer Params : register(b0, space2) {
    float4x4 View, Proj, InvView, InvProj;
    float3 Position;
    float Time;
    uint32_t FrameIndex;
}

[shader("compute")]
[numthreads(16, 16, 1)]
void main(uint3 id : SV_DispatchThreadID) {
    uint w, h;
    Canvas.GetDimensions(w, h);
    if (id.x >= w || id.y >= h) return;

    float2 uv = (id.xy / float2(w, h)) * 2.0 - 1.0;

    float4 c = float4(float2(sin(Time)), 0, 0);
    Canvas[id.xy] = c;
}