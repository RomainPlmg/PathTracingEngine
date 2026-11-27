#include "Renderer.hpp"

#include <algorithm>

#include "Frame.hpp"
#include "GpuDevice.hpp"
#include "ImGuiLayer.hpp"
#include "Log.hpp"

Renderer::Renderer(const GpuDevice& device)
    : m_Device(device), m_Uploads(device, 0xFFFF), m_Time(SDL_NS_TO_SECONDS(static_cast<float>(SDL_GetTicksNS()))) {
    LOG_INFO("Renderer created");

    m_Stats.apiName = SDL_GetGPUDeviceDriver(m_Device.GetHandle());
    std::ranges::transform(m_Stats.apiName, m_Stats.apiName.begin(), [](unsigned char c) { return std::toupper(c); });

    SDL_PropertiesID props = SDL_GetGPUDeviceProperties(device.GetHandle());
    m_Stats.gpuName = SDL_GetStringProperty(props, SDL_PROP_GPU_DEVICE_NAME_STRING, "Unknown GPU");
}

void Renderer::RenderFrame(Frame& frame, const FrameData& data) {
    for (auto& pass : m_Passes) {
        pass->Prepare(m_Uploads, data);
    }
    m_Uploads.Flush(frame.GetCommandBuffer());

    for (auto& pass : m_Passes) {
        pass->Execute(frame, data);
    }

    if (m_Output && frame.HasSwapchain()) {
        frame.BlitOn(*m_Output);
    }

    if (m_ImGui) {
        m_ImGui->Render(frame);
    }

    // Update time
    float now = SDL_NS_TO_SECONDS(static_cast<float>(SDL_GetTicksNS()));
    m_Stats.dt = now - m_Time;
    m_Time = now;
    m_Stats.fps = static_cast<uint32_t>(1.0f / m_Stats.dt);
}

void Renderer::HandleEvent(const SDL_Event& event) {
    if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        auto const width = event.window.data1;
        auto const height = event.window.data2;
        m_Stats.width = width;
        m_Stats.height = height;
        for (auto& pass : m_Passes) {
            pass->OnResize(width, height);
        }
    }
}