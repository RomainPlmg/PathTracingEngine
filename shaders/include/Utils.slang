// Duff paper, see https://www.jcgt.org/published/0006/01/01/paper-lowres.pdf
void BuildONB(float3 normal, out float3 tangent, out float3 bitangent) {
    float sign = normal.z >= 0.0 ? 1.0 : -1.0;

    float a = -1.0 / (sign + normal.z);
    float b = normal.x * normal.y * a;

    tangent = float3(1.0 + sign * normal.x * normal.x * a, sign * b, -sign * normal.x);
    bitangent = float3(b, sign + normal.y * normal.y * a, -normal.y);
}
