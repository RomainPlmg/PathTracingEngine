import Intersection;
import Types;
import Random;
import Constants;
import Utils;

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
    uint RaysPerPixel;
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

    float3 totalRadiance = float3(0.0);
    float3 oldColor = Canvas[id.xy].rgb;

    for (uint rayIdx = 0; rayIdx < RaysPerPixel; rayIdx++) {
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
                // radiance += throughput * float3(1.0);
                break;
            }

            // Hit!
            Material material = Materials[info.materialID];
            radiance += throughput * material.emission * material.emissionStrength;

            float3 N = info.normal;
            float3 T, B;
            BuildONB(N, T, B);

            float3 Ve = -ray.direction;
            float3 Ve_local = float3(dot(Ve, T), dot(Ve, B), dot(Ve, N));

            // Estimate probility P to have reflect or diffuse light
            // Frenel estimated (N instead of Ne) because GGX has not been run to select microfacet
            float3 FEst = SampleFresnel(material, Ve, N);
            float P = max(FEst.x, max(FEst.y, FEst.z));
            P = lerp(P, 1.0, material.metallic);
            if (P < 1.0)
                P = clamp(P, 0.1, 0.9);

            float u = Pcg32ToFloat(randomState);

            if (u < P) {  // Reflect branch
                float alpha = max(material.roughness * material.roughness, 1e-4);
                float3 Ne_local =
                    SampleGGXVNDF(Ve_local, alpha, alpha, Pcg32ToFloat(randomState), Pcg32ToFloat(randomState));
                float3 Ne = normalize(Ne_local.x * T + Ne_local.y * B + Ne_local.z * N);

                float3 wi = reflect(ray.direction, Ne);
                if (dot(wi, N) <= 0.0)
                    break;

                float3 F = SampleFresnel(material, Ve, Ne);

                ray.direction = normalize(wi);
                throughput *= F / P;
            } else {  // Diffuse branch
                ray.direction = RandomHemisphere(N, randomState);
                throughput *= material.albedo * (1.0 - FEst) * (1.0 - material.metallic) / (1.0 - P);
            }

            // Russian roulette
            if (bounce > 2) {
                float p = max(throughput.x, max(throughput.y, throughput.z));  // Probability based on the troughput
                p = clamp(p, 0.05, 0.95);
                float rr = Pcg32ToFloat(randomState);
                if (rr > p)
                    break;
                throughput /= p;
            }

            ray.origin = info.point + N * EPSILON;
        }

        if (any(isnan(radiance) || isinf(radiance)))
            continue;

        totalRadiance = lerp(totalRadiance, radiance, 1.0 / (rayIdx + 1));
    }

    // Accumulation

    float3 newColor = SampleCount == 0 ? totalRadiance : lerp(oldColor, totalRadiance, 1.0 / (SampleCount + 1));
    Canvas[id.xy] = float4(newColor, 1.0);
}
