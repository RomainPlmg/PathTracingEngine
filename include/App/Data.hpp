#pragma once

#include <cstdint>
#include <glm/glm.hpp>

struct CameraUniforms {
    glm::mat4 view, proj, invView, invProj;
    glm::vec3 position;
};

struct FrameUniforms {
    glm::vec2 windowSize;
    float time;
    uint64_t frameIndex;
};