import Intersection;
import Types;
import Random;

[[vk::binding(0, 0)]]
StructuredBuffer<Sphere> Spheres;

[[vk::binding(0, 1)]]
RWTexture2D<float4> Canvas;

[[vk::binding(0, 2)]]
cbuffer Camera {
    float4x4 View, Proj, InvView, InvProj;
    float3 Position;
}

[[vk::binding(1, 2)]]
cbuffer Frame {
    float Time;
    uint SampleCount;
    uint NbSpheres;
}

Ray AcquireRay(float2 uv) {
    float4 viewPos = mul(InvProj, float4(uv, 1.0, 1.0));  // Convert from clip space to view space
    viewPos /= viewPos.w;

    float4 worldPos = mul(InvView, viewPos);  // Convert from view space to world space

    return { Position, normalize(worldPos.xyz - Position) };
}

[shader("compute")]
[numthreads(16, 16, 1)]
void PathTraceMain(uint3 id: SV_DispatchThreadID) {
    uint w, h;
    Canvas.GetDimensions(w, h);
    if (id.x >= w || id.y >= h)
        return;

    uint randomState = (id.y * w + id.x);
    randomState = Pcg32(randomState);
    randomState ^= SampleCount;
    randomState = Pcg32(randomState);

    float2 jitter = float2(Pcg32ToFloat(randomState), Pcg32ToFloat(randomState));
    float2 uv = ((id.xy + jitter) / float2(w, h)) * 2.0 - 1.0;

    Ray ray = AcquireRay(uv);

    HitInfo info = {};
    info.dist = 1e30;
    for (var i = 0; i < NbSpheres; i++) {
        HitInfo newInfo = HitSphere(ray, Spheres[i]);

        if (newInfo.dist >= 0 && newInfo.dist <= info.dist) {
            info = newInfo;
        }
    }

    float3 c = info.dist >= 0 ? abs(info.normal) : float3(0.0);

    // Accumulation
    float3 oldColor = Canvas[id.xy].rgb;
    float3 newColor = lerp(oldColor, c, 1.0 / (SampleCount + 1));

    Canvas[id.xy] = float4(newColor, 1.0);
}
