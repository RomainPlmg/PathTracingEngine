#include "Application.hpp"

#include <SDL3/SDL.h>

#include "Data.hpp"
#include "Frame.hpp"
#include "FrameData.hpp"
#include "PathTracingPass.hpp"

Application::Application()
    : m_Sdl(SDL_INIT_VIDEO), m_Window("Path Tracer", 1280, 720), m_Device(m_Window), m_Renderer(m_Device) {
    auto& pathTrace = m_Renderer.AddPass<PathTracingPass>(m_Device, 1280u, 720u);
    m_Renderer.SetOutput(&pathTrace.GetCanva());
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
        m_Window.HandleEvent(event);
    }
}

void Application::Update(float deltaTime) { m_CameraController.Update(m_Camera, deltaTime); }

void Application::Render(Frame& frame) {
    if (!frame.HasSwapchain()) {
        return;  // Minimized
    }

    CameraUniforms cameraData{};
    cameraData.view = m_Camera.GetView();
    cameraData.proj = m_Camera.GetProj(16.0 / 9.0);
    cameraData.invView = glm::inverse(cameraData.view);
    cameraData.invProj = glm::inverse(cameraData.proj);
    cameraData.position = m_Camera.GetPosition();

    FrameUniforms frameData{};
    frameData.windowSize = {frame.GetWidth(), frame.GetHeight()};
    frameData.time = SDL_NS_TO_SECONDS(static_cast<double>(SDL_GetTicksNS()));
    frameData.frameIndex = m_FrameIndex;

    FrameData data;
    data.Set<CameraUniforms>(cameraData);
    data.Set<FrameUniforms>(frameData);

    m_Renderer.RenderFrame(frame, data);

    m_FrameIndex++;
}
