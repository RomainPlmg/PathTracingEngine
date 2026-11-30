import Constants;
import Types;

// Duff paper, see https://www.jcgt.org/published/0006/01/01/paper-lowres.pdf
void BuildONB(float3 normal, out float3 tangent, out float3 bitangent) {
    float sign = normal.z >= 0.0 ? 1.0 : -1.0;

    float a = -1.0 / (sign + normal.z);
    float y = normal.x * normal.y * a;

    tangent = float3(1.0 + sign * normal.x * normal.x * a, sign * y, -sign * normal.x);
    bitangent = float3(y, sign + normal.y * normal.y * a, -normal.y);
}

// Pick a visible facet based on the ray direction, see https://jcgt.org/published/0007/04/01/paper.pdf
// Input Ve: view direction
// Input alpha_x, alpha_y: roughness parameters
// Input U1, U2: uniform random numbers
// Output Ne: normal sampled with PDF D_Ve(Ne) = G1(Ve) * max(0, dot(Ve, Ne)) * D(Ne) / Ve.z
float3 SampleGGXVNDF(float3 Ve, float alpha_x, float alpha_y, float U1, float U2) {
    // Section 3.2: transforming the view direction to the hemisphere configuration
    float3 Vh = normalize(float3(alpha_x * Ve.x, alpha_y * Ve.y, Ve.z));
    // Section 4.1: orthonormal basis (with special case if cross product is zero)
    // float3 T1, T2;
    // BuildONB(Vh, T1, T2);
    float lensq = Vh.x * Vh.x + Vh.y * Vh.y;
    float3 T1 = lensq > 0 ? float3(-Vh.y, Vh.x, 0) * rsqrt(lensq) : float3(1, 0, 0);
    float3 T2 = cross(Vh, T1);
    // Section 4.2: parameterization of the projected area
    float r = sqrt(U1);
    float phi = 2.0 * PI * U2;
    float t1 = r * cos(phi);
    float t2 = r * sin(phi);
    float s = 0.5 * (1.0 + Vh.z);
    t2 = (1.0 - s) * sqrt(1.0 - t1 * t1) + s * t2;
    // Section 4.3: reprojection onto hemisphere
    float3 Nh = t1 * T1 + t2 * T2 + sqrt(max(0.0, 1.0 - t1 * t1 - t2 * t2)) * Vh;
    // Section 3.4: transforming the normal back to the ellipsoid configuration
    float3 Ne = normalize(float3(alpha_x * Nh.x, alpha_y * Nh.y, max(0.0, Nh.z)));
    return Ne;
}

float3 SampleFresnel(Material material, float3 viewDir, float3 normal) {
    float3 F0 = lerp(0.04, material.albedo, material.metallic);
    float cosTheta = dot(viewDir, normal);
    float x = (1 - saturate(cosTheta));
    // Schlick approximation
    return F0 + (max(1.0 - material.roughness, F0) - F0) * (x * x * x * x * x);
}

// Tone mapping & Gamma correction. See https://code-note-vr.vercel.app/pathtracer-learning-tone-mapping
float3 ACESToneMapping(float3 c) {
    float x = 2.51;
    float y = 0.03;
    float z = 2.43;
    float a = 0.59;
    float b = 0.14;
    return clamp((c * (x * c + y)) / (c * (z * c + a) + b), 0.0, 1.0);
}

float3 LinearToSRGB(float3 c) {
    return lerp(12.92 * c, 1.055 * pow(c, float3(1.0 / 2.4)) - 0.055, step(0.0031308, c));
}
