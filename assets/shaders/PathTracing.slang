import Intersection;
import Types;

RWTexture2D<float4> Canvas : register(u0, space1);

cbuffer Camera : register(b0, space2) {
    float4x4 View, Proj, InvView, InvProj;
    float3 Position;
}

cbuffer Frame : register(b1, space2) {
    float2 WindowSize;
    float Time;
    uint32_t FrameIndex;
}

Ray AcquireRay(float2 uv) {
    float4 viewPos = mul(InvProj, float4(uv, 1.0, 1.0));  // Convert from clip space to view space
    viewPos /= viewPos.w;

    float4 worldPos = mul(InvView, viewPos);  // Convert from view space to world space

    return { Position, normalize(worldPos.xyz - Position) };
}

// TEST
static Sphere TEST_SPHERE = { float3(0.0, 0.0, 5.0), 1.0 };

[shader("compute")]
[numthreads(16, 16, 1)]
void main(uint3 id: SV_DispatchThreadID) {
    uint w, h;
    Canvas.GetDimensions(w, h);
    if (id.x >= w || id.y >= h)
        return;

    float2 uv = (id.xy / float2(w, h)) * 2.0 - 1.0;

    Ray ray = AcquireRay(uv);
    float t = HitSphere(ray, TEST_SPHERE);

    float3 c = t >= 0 ? float3(1.0) : float3(0.0);
    Canvas[id.xy] = float4(c, 1.0);
}
