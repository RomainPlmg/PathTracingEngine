struct Sphere {
    float3 center;
    float radius;
};

struct Ray {
    float3 origin;
    float3 direction;
};

struct HitInfo {
    float dist;
    float3 point;
    float3 normal;
};
