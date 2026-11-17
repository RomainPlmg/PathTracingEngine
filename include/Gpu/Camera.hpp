#pragma once

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>

class Frame;

class Camera {
   public:
    void SetPosition(const glm::vec3& position) { m_Position = position; }
    void SetYaw(float yaw) { m_Yaw = yaw; }
    void SetPitch(float pitch) { m_Pitch = pitch; }

    [[nodiscard]] glm::vec3 GetPosition() const { return m_Position; }
    [[nodiscard]] glm::vec3 GetFront() const { return m_Front; }
    [[nodiscard]] glm::vec3 GetRight() const { return m_Right; }
    [[nodiscard]] glm::vec3 GetUp() const { return m_Up; }
    [[nodiscard]] float GetYaw() const { return m_Yaw; }
    [[nodiscard]] float GetPitch() const { return m_Pitch; }
    [[nodiscard]] glm::mat4 GetView() const { return glm::lookAt(m_Position, m_Position + m_Front, m_Up); }
    [[nodiscard]] glm::mat4 GetProj(float aspect) const {
        return glm::perspective(glm::radians(m_Fov), aspect, 0.1f, 100.0f);
    }

    void Update();

   private:
    glm::vec3 m_Position{};
    glm::vec3 m_Front{};
    glm::vec3 m_Up{};
    glm::vec3 m_Right{};
    float m_Yaw = 0.0f;    // Rotation left/right
    float m_Pitch = 0.0f;  // Rotation up/down
    float m_Fov = 45.0f;
};