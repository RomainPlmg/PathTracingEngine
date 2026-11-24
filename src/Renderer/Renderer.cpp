#include "Renderer.hpp"

#include "Frame.hpp"
#include "Log.hpp"

Renderer::Renderer(const GpuDevice& device) : m_Device(device) { LOG_INFO("Renderer created"); }

void Renderer::RenderFrame(Frame& frame, const FrameData& data) {
    for (auto& pass : m_Passes) {
        pass->Execute(frame, data);
    }

    if (m_Output && frame.HasSwapchain()) {
        frame.BlitOn(*m_Output);
    }
}
