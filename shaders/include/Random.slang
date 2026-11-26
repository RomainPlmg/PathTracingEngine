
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
