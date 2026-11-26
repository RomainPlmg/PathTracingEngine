#include "Scene.hpp"

void Scene::AddSphere(const Sphere& sphere) {
    m_Spheres.push_back(sphere);
    m_Version++;
}

Scene Scene::CreateDefaultScene() {
    Scene scene;
    scene.AddSphere({.center = {-2.0f, 0.0f, 5.0f}, .radius = 1.0f});
    scene.AddSphere({.center = {2.0f, 0.0f, 5.0f}, .radius = 1.0f});
    scene.AddSphere({.center = {0.0f, -8.0f, 3.0f}, .radius = 3.0f});
    return scene;
}