#pragma once

#include "Camera.hpp"
#include "CameraController.hpp"
#include "GpuDevice.hpp"
#include "ImGuiPass.hpp"
#include "Renderer.hpp"
#include "Scene.hpp"
#include "SdlContext.hpp"
#include "Window.hpp"

class Frame;

class Application {
   public:
    Application();

    void Run();

   private:
    void ProcessEvents();
    void Update(float deltaTime);
    void Render(Frame& frame);

    SdlContext m_Sdl;
    Window m_Window;
    GpuDevice m_Device;
    Renderer m_Renderer;
    Camera m_Camera;
    CameraController m_CameraController;
    ImGuiPass m_ImGui;
    uint64_t m_FrameIndex = 0;
    Scene m_Scene;
};
