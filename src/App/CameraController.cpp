#include "CameraController.hpp"

#include "Camera.hpp"
#include "Input.hpp"

CameraController::CameraController() { Input::GetMousePosition(&m_LastMousePos.x, &m_LastMousePos.y); }

void CameraController::Update(Camera& camera, float deltaTime) {
    if (Input::IsMouseButtonPressed(SDL_BUTTON_MIDDLE)) {
        Input::EnableCursor(false);
        glm::vec2 mousePos{};
        Input::GetMousePosition(&mousePos.x, &mousePos.y);
        glm::vec2 mouseOffset = (m_LastMousePos - mousePos) * m_Sensitivity * deltaTime;
        camera.SetYaw(camera.GetYaw() - mouseOffset.x);
        auto pitch = camera.GetPitch() - mouseOffset.y;

        // Make sure that when pitch is out of bounds, screen doesn't get flipped
        pitch = std::min(pitch, 89.0f);
        pitch = std::max(pitch, -89.0f);
        camera.SetPitch(pitch);

    } else {
        Input::EnableCursor(true);
    }

    Input::GetMousePosition(&m_LastMousePos.x, &m_LastMousePos.y);

    camera.Update();
}