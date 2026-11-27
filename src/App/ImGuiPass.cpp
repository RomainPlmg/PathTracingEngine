#include "ImGuiPass.hpp"

#include <imgui.h>

#include <cstdint>

#include "GpuDevice.hpp"
#include "Window.hpp"

ImGuiPass::ImGuiPass(const Window& window, const GpuDevice& device)
    : m_Handle(window.GetHandle(), device), m_APIName(SDL_GetGPUDeviceDriver(device.GetHandle())) {
    SDL_PropertiesID props = SDL_GetGPUDeviceProperties(device.GetHandle());

    m_GPUName = SDL_GetStringProperty(props, SDL_PROP_GPU_DEVICE_NAME_STRING, "Unknown GPU");
}

void ImGuiPass::Draw() {
    m_Handle.BeginFrame();
    for (auto& panel : m_Panels) {
        panel->Draw();
    }
}

void ImGuiPass::HandleEvent(const SDL_Event& event) { m_Handle.HandleEvent(event); }