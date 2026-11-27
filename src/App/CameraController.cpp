#include "CameraController.hpp"

#include "Camera.hpp"
#include "Input.hpp"
#include "SDL3/SDL_keycode.h"

constexpr float velocity = 15.0f;

CameraController::CameraController() { Input::GetMousePosition(&m_LastMousePos.x, &m_LastMousePos.y); }

void CameraController::Update(Camera& camera, float deltaTime) {
    // Mouse
    if (Input::IsMouseButtonPressed(SDL_BUTTON_MIDDLE)) {
        Input::EnableCursor(false);
        glm::vec2 mousePos{};
        Input::GetMousePosition(&mousePos.x, &mousePos.y);
        glm::vec2 mouseOffset = (m_LastMousePos - mousePos) * m_Sensitivity * deltaTime;
        camera.SetYaw(camera.GetYaw() - mouseOffset.x);
        auto pitch = camera.GetPitch() + mouseOffset.y;

        // Make sure that when pitch is out of bounds, screen doesn't get flipped
        pitch = std::min(pitch, 89.0f);
        pitch = std::max(pitch, -89.0f);
        camera.SetPitch(pitch);

    } else {
        Input::EnableCursor(true);
    }

    Input::GetMousePosition(&m_LastMousePos.x, &m_LastMousePos.y);

    // Keyboard
    glm::vec3 frontXZ = glm::normalize(glm::vec3(camera.GetFront().x, 0.0f, camera.GetFront().z));
    glm::vec3 rightXZ = glm::normalize(glm::vec3(camera.GetRight().x, 0.0f, camera.GetRight().z));

    auto worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 dir{0.0f};
    if (Input::IsKeyPressed(SDLK_D)) {
        dir += rightXZ;
    }
    if (Input::IsKeyPressed(SDLK_A)) {
        dir -= rightXZ;
    }
    if (Input::IsKeyPressed(SDLK_W)) {
        dir += frontXZ;
    }
    if (Input::IsKeyPressed(SDLK_S)) {
        dir -= frontXZ;
    }
    if (Input::IsKeyPressed(SDLK_SPACE)) {
        dir += worldUp;
    }
    if (Input::IsKeyPressed(SDLK_LSHIFT)) {
        dir -= worldUp;
    }

    auto camPos = camera.GetPosition();
    camPos += dir * velocity * deltaTime;
    camera.SetPosition(camPos);

    camera.Update();
}