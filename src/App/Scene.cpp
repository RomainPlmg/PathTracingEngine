#include "Scene.hpp"

void Scene::AddSphere(const Sphere& sphere) {
    m_Spheres.push_back(sphere);
    m_Settings.nbSpheres++;
    m_Version++;
}

void Scene::AddQuad(std::array<Vertex, 4> vertices) {
    const auto base = static_cast<uint32_t>(m_Vertices.size());

    for (const auto& vertex : vertices) {
        m_Vertices.push_back(vertex);
        m_Settings.nbVertices++;
    }

    // Triangle 1
    m_Indices.push_back(base + 0);
    m_Indices.push_back(base + 1);
    m_Indices.push_back(base + 2);
    // Triangle 2
    m_Indices.push_back(base + 0);
    m_Indices.push_back(base + 2);
    m_Indices.push_back(base + 3);

    m_Settings.nbIndices += 6;

    m_Version++;
}

void Scene::AddMaterial(const Material& material) {
    m_Materials.push_back(material);
    m_Version++;
}

Scene Scene::CreateDefaultScene() {
    Scene scene;

    scene.AddMaterial({
        .albedo = {0.8f, 0.8f, 0.8f},
        .roughness = 1.0f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 0.0f,
    });
    scene.AddMaterial({
        .albedo = {1.0f, 0.0f, 0.0f},
        .roughness = 1.0f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 0.0f,
    });
    scene.AddMaterial({
        .albedo = {0.0f, 1.0f, 0.0f},
        .roughness = 1.0f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 0.0f,
    });
    scene.AddMaterial({
        .albedo = {0.0f, 0.0f, 0.0f},
        .roughness = 1.0f,
        .emission = {1.0f, 1.0f, 1.0f},
        .emissionStrength = 10.0f,
        .metallic = 0.0f,
    });
    scene.AddMaterial({
        .albedo = {0.8f, 0.8f, 0.8f},
        .roughness = 0.01f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 1.0f,
    });
    scene.AddMaterial({
        .albedo = {0.9f, 0.9f, 0.9f},
        .roughness = 0.01f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 0.0f,
    });
    scene.AddMaterial({
        .albedo = {0.1f, 0.9f, 0.1f},
        .roughness = 1.0f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 0.0f,
    });
    scene.AddMaterial({
        .albedo = {0.9f, 0.1f, 0.1f},
        .roughness = 0.7f,
        .emission = {},
        .emissionStrength = 0.0f,
        .metallic = 1.0f,
    });

    /***************************/
    /* Build Cornell Box       */
    /***************************/
    // Floor (White)
    scene.AddQuad({
        Vertex{.position = {-1.0f, -1.0f, 1.0f}, .normal = {0.0f, 1.0f, 0.0f}, .materialID = 0},
        Vertex{.position = {1.0f, -1.0f, 1.0f}, .normal = {0.0f, 1.0f, 0.0f}, .materialID = 0},
        Vertex{.position = {1.0f, -1.0f, -1.0f}, .normal = {0.0f, 1.0f, 0.0f}, .materialID = 0},
        Vertex{.position = {-1.0f, -1.0f, -1.0f}, .normal = {0.0f, 1.0f, 0.0f}, .materialID = 0},
    });

    // Ceil (White)
    scene.AddQuad({
        Vertex{.position = {-1.0f, 1.0f, -1.0f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 0},
        Vertex{.position = {1.0f, 1.0f, -1.0f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 0},
        Vertex{.position = {1.0f, 1.0f, 1.0f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 0},
        Vertex{.position = {-1.0f, 1.0f, 1.0f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 0},
    });

    // Back Wall (White)
    scene.AddQuad({
        Vertex{.position = {-1.0f, -1.0f, -1.0f}, .normal = {0.0f, 0.0f, 1.0f}, .materialID = 0},
        Vertex{.position = {1.0f, -1.0f, -1.0f}, .normal = {0.0f, 0.0f, 1.0f}, .materialID = 0},
        Vertex{.position = {1.0f, 1.0f, -1.0f}, .normal = {0.0f, 0.0f, 1.0f}, .materialID = 0},
        Vertex{.position = {-1.0f, 1.0f, -1.0f}, .normal = {0.0f, 0.0f, 1.0f}, .materialID = 0},
    });

    // Left Wall (Red)
    scene.AddQuad({
        Vertex{.position = {-1.0f, -1.0f, 1.0f}, .normal = {1.0f, 0.0f, 0.0f}, .materialID = 1},
        Vertex{.position = {-1.0f, -1.0f, -1.0f}, .normal = {1.0f, 0.0f, 0.0f}, .materialID = 1},
        Vertex{.position = {-1.0f, 1.0f, -1.0f}, .normal = {1.0f, 0.0f, 0.0f}, .materialID = 1},
        Vertex{.position = {-1.0f, 1.0f, 1.0f}, .normal = {1.0f, 0.0f, 0.0f}, .materialID = 1},
    });

    // Right Wall (Green)
    scene.AddQuad({
        Vertex{.position = {1.0f, -1.0f, -1.0f}, .normal = {-1.0f, 0.0f, 0.0f}, .materialID = 2},
        Vertex{.position = {1.0f, -1.0f, 1.0f}, .normal = {-1.0f, 0.0f, 0.0f}, .materialID = 2},
        Vertex{.position = {1.0f, 1.0f, 1.0f}, .normal = {-1.0f, 0.0f, 0.0f}, .materialID = 2},
        Vertex{.position = {1.0f, 1.0f, -1.0f}, .normal = {-1.0f, 0.0f, 0.0f}, .materialID = 2},
    });

    // Ceiling Light
    scene.AddQuad({
        Vertex{.position = {-0.25f, 0.999f, -0.25f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 3},
        Vertex{.position = {0.25f, 0.999f, -0.25f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 3},
        Vertex{.position = {0.25f, 0.999f, 0.25f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 3},
        Vertex{.position = {-0.25f, 0.999f, 0.25f}, .normal = {0.0f, -1.0f, 0.0f}, .materialID = 3},
    });

    scene.AddSphere({.center = {0.0f, -0.8f, -0.2f}, .radius = 0.2f, .materialID = 4});
    scene.AddSphere({.center = {0.5f, -0.7f, 0.3f}, .radius = 0.3f, .materialID = 5});
    scene.AddSphere({.center = {-0.5f, -0.75f, 0.4f}, .radius = 0.25f, .materialID = 6});
    scene.AddSphere({.center = {0.0f, -0.92f, 0.7f}, .radius = 0.08f, .materialID = 7});

    return scene;
}