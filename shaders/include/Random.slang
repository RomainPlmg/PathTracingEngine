import Constants;
import Utils;

/*
 * Permuted Congruential Generator
 */
static const uint multiplier = 747796405u;
static const uint increment = 2891336453u;

uint Pcg32(inout uint state) {
    state = state * multiplier + increment;
    uint x = (state >> 28) + 4;
    x = ((state >> x) ^ state) * 277803737u;
    return (x >> 22) ^ x;
}

float Pcg32ToFloat(inout uint state) {
    uint x = Pcg32(state) >> 8;  // Keep 24 MSB (float has 24 bits of precision)
    return x * (1.0 / 16777216.0);
}

float2 RandomPointOnDisk(inout uint state) {
    float angle = Pcg32ToFloat(state) * TWO_PI;  // Peek a random
    float2 p = float2(cos(angle), sin(angle));   // Random point on a circle of radius 1
    return p * sqrt(Pcg32ToFloat(state));  // Random point on a disk of radius one. SQRT is for the uniform distribution
}

// Uses Malley projection to give more importance to rays near from the normal angle
float3 RandomHemisphere(float3 normal, inout uint state) {
    float2 d = RandomPointOnDisk(state);                    // Sample unit disk
    float z = sqrt(max(0.0, 1.0 - d.x * d.x - d.y * d.y));  // Malley's projection

    float3 localDir = float3(d, z);

    // Build orthonormal basis
    float3 tangent, bitangent;
    BuildONB(normal, tangent, bitangent);

    //  Transform local direction to world space
    return normalize(localDir.x * tangent + localDir.y * bitangent + localDir.z * normal);
}
