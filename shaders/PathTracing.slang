import Intersection;
import Types;
import Random;
import Constants;

[[vk::binding(0, 0)]]
StructuredBuffer<Sphere> Spheres;

[[vk::binding(1, 0)]]
StructuredBuffer<Material> Materials;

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
    uint FrameIndex;
    uint SampleCount;
}

[[vk::binding(2, 2)]]
cbuffer Scene {
    uint NbSpheres;
}

[[vk::binding(3, 2)]]
cbuffer Settings {
    uint MaxBounces;
}

float3 GetEnvironmentColour(Ray ray) {
    float skyGradient = saturate(ray.direction.y * 4);
    return lerp(float3(1.0), float3(0.2, 0.3, 1.0), skyGradient);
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
    randomState ^= FrameIndex;
    randomState = Pcg32(randomState);

    float2 jitter = float2(Pcg32ToFloat(randomState), Pcg32ToFloat(randomState));
    float2 uv = ((id.xy + jitter) / float2(w, h)) * 2.0 - 1.0;
    uv.y = -uv.y;

    // MAIN LOOP, number of bounces
    Ray ray = AcquireRay(uv);
    float3 throughput = 1.0;
    float3 radiance = 0.0;

    for (uint bounce = 0; bounce < MaxBounces; bounce++) {
        // Iterate on spheres to check the hit point
        HitInfo info = {};
        info.dist = 1e30;
        for (uint i = 0; i < NbSpheres; i++) {
            HitInfo newInfo = HitSphere(ray, Spheres[i]);

            if (newInfo.hit && newInfo.dist <= info.dist) {
                info = newInfo;
            }
        }

        if (!info.hit) {  // No hit
            radiance += throughput * GetEnvironmentColour(ray);
            break;
        }

        // Hit!
        Material material = Materials[info.materialID];
        radiance += throughput * material.emission * material.emissionStrength;
        throughput *= material.albedo;

        // Russian roulette
        if (bounce > 2) {
            float p = max3(throughput.x, throughput.y, throughput.z);  // Probability based on the troughput
            p = clamp(p, 0.05, 0.95);
            float rr = Pcg32ToFloat(randomState);
            if (rr > p)
                break;
            throughput /= p;
        }

        // Prepare the ray for the next bounce
        ray.origin = info.point + info.normal * EPSILON;
        ray.direction = RandomHemisphere(info.normal, randomState);
    }

    if (any(isnan(radiance) || isinf(radiance))) return;

    // Accumulation
    float3 oldColor = Canvas[id.xy].rgb;
    float3 newColor = SampleCount == 0 ? radiance : lerp(oldColor, radiance, 1.0 / (SampleCount + 1));

    Canvas[id.xy] = float4(newColor, 1.0);
}
