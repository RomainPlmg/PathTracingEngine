#pragma once

#include <array>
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

struct Vertex {
    glm::vec3 position;
    alignas(16) glm::vec3 normal;
    uint32_t materialID;
};
static_assert(sizeof(Vertex) == 32);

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
    struct alignas(16) Settings {
        uint32_t nbSpheres = 0;
        uint32_t nbVertices = 0;
        uint32_t nbIndices = 0;
    };

    void AddSphere(const Sphere& sphere);
    void AddQuad(std::array<Vertex, 4> vertices);
    void AddMaterial(const Material& material);

    [[nodiscard]] std::span<const Sphere> GetSpheres() const { return m_Spheres; }
    [[nodiscard]] std::span<const Vertex> GetVertices() const { return m_Vertices; }
    [[nodiscard]] std::span<const uint32_t> GetIndices() const { return m_Indices; }
    [[nodiscard]] std::span<const Material> GetMaterials() const { return m_Materials; }
    [[nodiscard]] const Settings& GetSettings() const { return m_Settings; }
    [[nodiscard]] uint64_t GetVersion() const { return m_Version; }

    static Scene CreateDefaultScene();

   private:
    std::vector<Sphere> m_Spheres;
    std::vector<Vertex> m_Vertices;
    std::vector<uint32_t> m_Indices;
    std::vector<Material> m_Materials;
    Settings m_Settings{};
    uint64_t m_Version = 0;
};