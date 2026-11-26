#pragma once

#include <glm/glm.hpp>

class Camera;

class CameraController {
   public:
    CameraController();
    void Update(Camera& camera, float deltaTime);

   private:
    glm::vec2 m_LastMousePos{};
    float m_Sensitivity = 30.0f;
};