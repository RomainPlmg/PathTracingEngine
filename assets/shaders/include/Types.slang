struct Ray {
    float3 origin;
    float3 direction;
};

struct Sphere {
    float3 center;
    float radius;
};

struct HitInfo {
    bool hit;
    float distance;
    float3 point;
    float3 normal;
};