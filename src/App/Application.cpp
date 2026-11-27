#include "Application.hpp"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <cstring>

#include "Data.hpp"
#include "Frame.hpp"
#include "FrameData.hpp"
#include "PostProcessingPass.hpp"
#include "RenderSettingsPanel.hpp"
#include "SDL3/SDL_events.h"

Application::Application()
    : m_Sdl(SDL_INIT_VIDEO),
      m_Window("Path Tracer", 1280, 720),
      m_Device(m_Window),
      m_Renderer(m_Device),
      m_Gui(m_Window, m_Device),
      m_Scene(Scene::CreateDefaultScene()) {
    auto& pathTracingPass = m_Renderer.AddPass<PathTracingPass>(m_Device, 1280u, 720u);
    auto& postProcessingPass =
        m_Renderer.AddPass<PostProcessingPass>(m_Device, pathTracingPass.GetCanvas(), 1280u, 720u);

    m_Gui.AddPanel<RenderSettingsPanel>(m_Renderer.GetStats(), pathTracingPass.GetSettings(),
                                        postProcessingPass.GetSettings());

    m_Renderer.SetOutput(&postProcessingPass.GetCanvas());
    m_Renderer.SetImGuiLayer(m_Gui.GetHandle());
}

void Application::Run() {
    auto lastTime = SDL_GetTicksNS();

    while (!m_Window.ShouldClose()) {
        ProcessEvents();

        const auto now = SDL_GetTicksNS();
        const float deltaTime = static_cast<float>(now - lastTime) / 1e9f;
        lastTime = now;
        Update(deltaTime);

        Frame frame = m_Device.BeginFrame();
        Render(frame);
    }

    m_Device.WaitIdle();
}

void Application::ProcessEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
            m_SampleCount = 0;
        }

        m_Window.HandleEvent(event);
        m_Renderer.HandleEvent(event);
        m_Gui.HandleEvent(event);
    }
}

void Application::Update(float deltaTime) {
    if (!ImGui::GetIO().WantCaptureMouse) {
        m_CameraController.Update(m_Camera, deltaTime);
    }
}

void Application::Render(Frame& frame) {
    if (!frame.HasSwapchain()) {
        return;  // Minimized
    }

    float aspect = static_cast<float>(frame.GetWidth()) / static_cast<float>(frame.GetHeight());

    CameraUniforms cameraState{};
    cameraState.view = m_Camera.GetView();
    cameraState.proj = m_Camera.GetProj(aspect);
    cameraState.invView = glm::inverse(cameraState.view);
    cameraState.invProj = glm::inverse(cameraState.proj);
    cameraState.position = m_Camera.GetPosition();

    if (std::memcmp(&cameraState, &m_CameraState, sizeof(m_CameraState)) != 0) {
        m_SampleCount = 0;
    }

    m_CameraState = cameraState;

    FrameUniforms frameData{};
    frameData.time = SDL_NS_TO_SECONDS(static_cast<double>(SDL_GetTicksNS()));
    frameData.frameIndex = m_FrameIndex;
    frameData.sampleCount = m_SampleCount;

    FrameData data;
    data.Set<CameraUniforms>(m_CameraState);
    data.Set<FrameUniforms>(frameData);
    data.Set<Scene>(m_Scene);

    if (m_Gui.Draw()) {
        m_SampleCount = 0;
    }

    m_Renderer.RenderFrame(frame, data);

    m_SampleCount++;
    m_FrameIndex++;
}
