struct Sphere {
    float3 center;
    float radius;
    uint materialID;
};

struct Ray {
    float3 origin;
    float3 direction;
};

struct HitInfo {
    bool hit;
    float dist;
    float3 point;
    float3 normal;
    uint materialID;
    bool frontFace;
};

struct Material {
    float3 albedo;
    float roughness;
    float3 emission;
    float emissionStrength;
    float metallic;
};
