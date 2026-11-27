import Constants;

// Duff paper, see https://www.jcgt.org/published/0006/01/01/paper-lowres.pdf
void BuildONB(float3 normal, out float3 tangent, out float3 bitangent) {
    float sign = normal.z >= 0.0 ? 1.0 : -1.0;

    float a = -1.0 / (sign + normal.z);
    float y = normal.x * normal.y * a;

    tangent = float3(1.0 + sign * normal.x * normal.x * a, sign * y, -sign * normal.x);
    bitangent = float3(y, sign + normal.y * normal.y * a, -normal.y);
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

float3 AgxToneMapping(float3 c) {
    c = mul(c, AGX_MAT);
    c = clamp(c, 1e-10, 1.0);
    c = log2(c);

    return c;
}

float3 LinearToSRGB(float3 c) {
    return lerp(12.92 * c, 1.055 * pow(c, float3(1.0 / 2.4)) - 0.055, step(0.0031308, c));
}
