#include "Camera.hpp"

void Camera::Update() {  // Calculate the new Front vector
    glm::vec3 front(0.0f);
    front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front.y = sin(glm::radians(m_Pitch));
    front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    m_Front = glm::normalize(front);

    auto worldUp = glm::vec3(0, 1, 0);
    m_Right = glm::normalize(glm::cross(m_Front, worldUp));
    m_Up = glm::normalize(glm::cross(m_Right, m_Front));
}