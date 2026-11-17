#pragma once

#include <cstdint>
#include <glm/glm.hpp>

struct RenderView {
    glm::mat4 view, proj, invView, invProj;
    glm::vec3 position;
    float time;
    uint32_t frameIndex;
};
