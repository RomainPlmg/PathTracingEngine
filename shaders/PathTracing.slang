/*
 * PathTracing.slang
 *
 * Main compute shader: one thread = one pixel.
 * For each pixel we shoot RaysPerPixel camera rays, follow each of them for up to MaxBounces bounces
 * (a "path"), and estimate the incoming radiance. The result is then averaged with the previous frames
 * (progressive accumulation) and stored in the HDR canvas. Tone mapping happens later, in PostProcessing.slang.
 *
 * Material model (see Utils.slang): a simplified metallic/roughness BRDF made of
 *   - a specular lobe (GGX microfacets, sampled with VNDF),
 *   - a diffuse lobe (Lambertian, cosine-weighted sampling).
 * At each hit, ONE of the two lobes is picked randomly and the throughput is divided by the probability of
 * having picked it, which keeps the estimator unbiased.
 */

import Intersection;
import Types;
import Random;
import Constants;
import Utils;

// ---------------------------------------------------------------------------------------------------------------------
// Resources (set 0: read-only scene data, set 1: output, set 2: uniforms)
// ---------------------------------------------------------------------------------------------------------------------

[[vk::binding(0, 0)]]
StructuredBuffer<Sphere> Spheres;

[[vk::binding(1, 0)]]
StructuredBuffer<Vertex> Vertices;

[[vk::binding(2, 0)]]
StructuredBuffer<uint> Indices;

[[vk::binding(3, 0)]]
StructuredBuffer<Material> Materials;

// HDR accumulation buffer. Holds the running average of the radiance of every pixel (linear colour space).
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
    uint FrameIndex;   // Monotonic frame counter, used to decorrelate the random numbers between frames
    uint SampleCount;  // Number of frames already accumulated since the last reset (0 = start from scratch)
}

[[vk::binding(2, 2)]]
cbuffer Scene {
    uint NbSpheres;
    uint NbVertices;
    uint NbIndices;
}

[[vk::binding(3, 2)]]
cbuffer Settings {
    uint MaxBounces;    // Maximum path length
    uint RaysPerPixel;  // Samples per pixel, per frame
}

// ---------------------------------------------------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------------------------------------------------

// Colour of the sky seen by a ray that escapes the scene (white at the horizon, blue above).
// It is also the only light source of the scene besides emissive materials.
float3 GetEnvironmentColour(Ray ray) {
    float skyGradient = saturate(ray.direction.y);
    return lerp(float3(1.0), float3(0.7, 0.7, 0.8), skyGradient);
}

// Builds the world-space camera ray going through the point `uv` of the screen.
// uv is in normalised device coordinates, [-1, 1] on both axes.
Ray AcquireRay(float2 uv) {
    float4 viewPos = mul(InvProj, float4(uv, 1.0, 1.0));  // Convert from clip space to view space
    viewPos /= viewPos.w;

    float4 worldPos = mul(InvView, viewPos);  // Convert from view space to world space

    return { Position, normalize(worldPos.xyz - Position) };
}

// ---------------------------------------------------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------------------------------------------------

[shader("compute")]
[numthreads(16, 16, 1)]
void PathTraceMain(uint3 id: SV_DispatchThreadID) {
    uint w, h;
    Canvas.GetDimensions(w, h);
    if (id.x >= w || id.y >= h)  // The dispatch is rounded up to a multiple of the group size
        return;

    // Random number generator state, unique for each (pixel, frame) couple
    uint randomState = (id.y * w + id.x);
    randomState = Pcg32(randomState);
    randomState ^= FrameIndex;
    randomState = Pcg32(randomState);

    float3 totalRadiance = float3(0.0);
    float3 oldColor = Canvas[id.xy].rgb;

    uint validSampleCount = 0;
    for (uint rayIdx = 0; rayIdx < RaysPerPixel; rayIdx++) {
        // Random position inside the pixel: this gives free anti-aliasing once accumulated
        float2 jitter = float2(Pcg32ToFloat(randomState), Pcg32ToFloat(randomState));
        float2 uv = ((id.xy + jitter) / float2(w, h)) * 2.0 - 1.0;
        uv.y = -uv.y;

        Ray ray = AcquireRay(uv);
        float3 throughput = 1.0;  // Fraction of the light that survives the bounces so far
        float3 radiance = 0.0;    // Light gathered along this path

        // ---- Follow the path, one bounce per iteration ----
        for (uint bounce = 0; bounce < MaxBounces; bounce++) {
            // Closest intersection (brute force over all spheres)
            HitInfo info = {};
            info.dist = 1e30;

            // Loop on spheres
            for (uint i = 0; i < NbSpheres; i++) {
                HitInfo newInfo = HitSphere(ray, Spheres[i]);

                if (newInfo.hit && newInfo.dist <= info.dist) {
                    info = newInfo;
                }
            }

            // Loop on triangles
            for (uint i = 0; i < NbIndices; i += 3) {
                // Moller-Trumbore intersection
                Triangle tri = {
                    Vertices[Indices[i]],
                    Vertices[Indices[i + 1]],
                    Vertices[Indices[i + 2]],
                };
                HitInfo newInfo = HitTriangle(ray, tri);

                if (newInfo.hit && newInfo.dist <= info.dist) {
                    info = newInfo;
                }
            }

            // The ray escaped: it collects the sky light and the path ends
            if (!info.hit) {
                // radiance += throughput * GetEnvironmentColour(ray);
                radiance += throughput * float3(0.02);
                break;
            }

            // The ray hit a surface: add its emission
            Material material = Materials[info.materialID];
            radiance += throughput * material.emission * material.emissionStrength;

            // Local frame around the normal. The GGX sampling works in this tangent space (N = +Z)
            float3 N = info.normal;
            float3 T, B;
            BuildONB(N, T, B);

            float3 Ve = -ray.direction;  // Direction towards the viewer
            float3 Ve_local = float3(dot(Ve, T), dot(Ve, B), dot(Ve, N));

            // Probability P of choosing the specular lobe (otherwise: diffuse).
            // Fresnel is evaluated with the geometric normal N, as an estimate, because the microfacet normal
            // is not known yet (it is sampled in the specular branch).
            // Metals have no diffuse lobe, so P goes to 1 with `metallic`.
            float3 FEst = EvaluateFresnel(material, Ve, N);
            float P = max(FEst.x, max(FEst.y, FEst.z));
            P = lerp(P, 1.0, material.metallic);
            if (P < 1.0)
                P = clamp(P, 0.1, 0.9);  // Never starve a lobe, it would create noise

            float u = Pcg32ToFloat(randomState);

            if (u < P) {
                // ---- Specular branch: reflect on a randomly picked GGX microfacet ----
                float alpha = max(material.roughness * material.roughness, 1e-4);
                float3 Ne_local =
                    SampleGGXVNDF(Ve_local, alpha, alpha, Pcg32ToFloat(randomState), Pcg32ToFloat(randomState));
                float3 Ne = normalize(Ne_local.x * T + Ne_local.y * B + Ne_local.z * N);

                float3 wi = reflect(ray.direction, Ne);
                if (dot(wi, N) <= 0.0)  // Reflected below the surface: the path is absorbed
                    break;

                float3 F = EvaluateFresnel(material, Ve, Ne);

                // With VNDF sampling, the weight of the sample simplifies to F * G1(wi)
                // (the D and cosine terms cancel out with the PDF)
                ray.direction = normalize(wi);
                throughput *= F * G1(N, wi, alpha) / P;
            } else {
                // ---- Diffuse branch: Lambertian, cosine-weighted sampling ----
                // The cosine and 1/PI terms cancel out with the PDF, so only the albedo remains.
                // (1 - F) keeps the energy conserved: light reflected by the specular lobe is not diffused.
                ray.direction = RandomHemisphere(N, randomState);
                throughput *= material.albedo * (1.0 - FEst) * (1.0 - material.metallic) / (1.0 - P);
            }

            // Russian roulette: after a few bounces, randomly kill the paths that carry little light.
            // The survivors are boosted by 1/p, so the result stays unbiased.
            if (bounce > 2) {
                float p = max(throughput.x, max(throughput.y, throughput.z));
                p = clamp(p, 0.05, 0.95);
                float rr = Pcg32ToFloat(randomState);
                if (rr > p)
                    break;
                throughput /= p;
            }

            // Start the next ray slightly above the surface to avoid hitting it again (self-intersection)
            ray.origin = info.point + N * EPSILON;
        }

        // Discard invalid samples so that a single NaN/Inf can't poison the accumulation forever
        if (any(isnan(radiance) || isinf(radiance)))
            continue;

        // Running average of this frame's samples
        validSampleCount++;
        totalRadiance = lerp(totalRadiance, radiance, 1.0 / (validSampleCount));
    }

    // Progressive accumulation: running average with the previous frames.
    // On the first frame (after a reset) we overwrite the old content instead of blending with it.
    float3 newColor = SampleCount == 0 ? totalRadiance : lerp(oldColor, totalRadiance, 1.0 / (SampleCount + 1));
    Canvas[id.xy] = float4(newColor, 1.0);
}
