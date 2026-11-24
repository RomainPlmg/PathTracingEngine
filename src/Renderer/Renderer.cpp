#include "Renderer.hpp"

#include "Frame.hpp"
#include "Log.hpp"
#include "ImGuiLayer.hpp"

Renderer::Renderer(const GpuDevice& device) : m_Device(device) { LOG_INFO("Renderer created"); }

void Renderer::RenderFrame(Frame& frame, const FrameData& data) {
    for (auto& pass : m_Passes) {
        pass->Execute(frame, data);
    }

    if (m_Output && frame.HasSwapchain()) {
        frame.BlitOn(*m_Output);
    }

    if (m_ImGui) {
        m_ImGui->Render(frame);
    }
}

void Renderer::HandleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        auto const width = event.window.data1;
        auto const height = event.window.data2;
        for (auto& pass : m_Passes) {
            pass->OnResize(width, height);
        }
    }
}