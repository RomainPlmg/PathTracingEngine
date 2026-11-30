#include "Scene.hpp"

void Scene::AddSphere(const Sphere& sphere) {
    m_Spheres.push_back(sphere);
    m_Version++;
}

void Scene::AddMaterial(const Material& material) {
    m_Materials.push_back(material);
    m_Version++;
}

Scene Scene::CreateDefaultScene() {
    Scene scene;

    scene.AddMaterial(
        {.albedo = {0.8f, 0.2f, 0.2f}, .roughness = 0.1f, .emission = {}, .emissionStrength = 0.0f, .metallic = 1.0f});
    scene.AddMaterial(
        {.albedo = {0.2f, 0.8f, 0.2f}, .roughness = 0.05f, .emission = {}, .emissionStrength = 0.0f, .metallic = 0.0f});
    scene.AddMaterial(
        {.albedo = {1.0f, 1.0f, 1.0f}, .roughness = 1.0f, .emission = {}, .emissionStrength = 0.0f, .metallic = 0.0f});

    scene.AddSphere({.center = {-2.0f, 0.0f, 5.0f}, .radius = 1.0f, .materialID = 0});
    scene.AddSphere({.center = {2.0f, 0.0f, 5.0f}, .radius = 1.0f, .materialID = 1});
    scene.AddSphere({.center = {0.0f, -101.0f, 5.0f}, .radius = 100.0f, .materialID = 2});

    return scene;
}