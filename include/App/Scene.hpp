#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <span>
#include <vector>

struct Sphere {
    glm::vec3 center;
    float radius;
    alignas(16) uint32_t materialID;
};
static_assert(sizeof(Sphere) == 32);

struct Material {
    glm::vec3 albedo;
    float roughness;
    glm::vec3 emission;
    float emissionStrength;
    alignas(16) float metallic;
};
static_assert(sizeof(Material) == 48);

class Scene {
   public:
    void AddSphere(const Sphere& sphere);
    void AddMaterial(const Material& material);

    [[nodiscard]] std::span<const Sphere> GetSpheres() const { return m_Spheres; }
    [[nodiscard]] std::span<const Material> GetMaterials() const { return m_Materials; }
    [[nodiscard]] uint64_t GetVersion() const { return m_Version; }

    static Scene CreateDefaultScene();

   private:
    std::vector<Sphere> m_Spheres;
    std::vector<Material> m_Materials;
    uint64_t m_Version = 0;
};