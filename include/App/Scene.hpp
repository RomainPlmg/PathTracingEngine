#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <span>

struct Sphere {
    glm::vec3 center;
    float radius;
};

class Scene {
   public:
    void AddSphere(const Sphere& sphere);

    [[nodiscard]] std::span<const Sphere> GetSpheres() const { return m_Spheres; }
    [[nodiscard]] uint64_t GetVersion() const { return m_Version; }

    static Scene CreateDefaultScene();

   private:
    std::vector<Sphere> m_Spheres;
    uint64_t m_Version = 0;
};