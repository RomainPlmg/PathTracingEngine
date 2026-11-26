#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <string>

struct CameraUniforms {
    glm::mat4 view, proj, invView, invProj;
    glm::vec3 position;
};

struct FrameUniforms {
    float time;
    uint32_t sampleCount;
    uint32_t nbSpheres;
};

struct GUIData {
    std::string gpuName;
    glm::uvec2 frameSize;
    float deltaTime;
};