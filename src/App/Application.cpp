#include "Application.hpp"

#include <SDL3/SDL.h>

#include "Frame.hpp"
#include "PathTracingPass.hpp"
#include "RenderView.hpp"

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
        // TODO: forward to input handling
    }
}

void Application::Update(float deltaTime) { m_CameraController.Update(m_Camera, deltaTime); }

void Application::Render(Frame& frame) {
    if (!frame.HasSwapchain()) {
        return;  // Minimized
    }

    RenderView view{};
    view.view = m_Camera.GetView();
    view.proj = m_Camera.GetProj(16.0 / 9.0);
    view.invView = glm::inverse(view.view);
    view.invProj = glm::inverse(view.proj);
    view.position = m_Camera.GetPosition();
    view.time = (SDL_NS_TO_SECONDS(static_cast<float>(SDL_GetTicksNS())));
    view.frameIndex = m_FrameIndex;

    m_Renderer.RenderFrame(frame, view);

    m_FrameIndex++;
}
