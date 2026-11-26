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

void ImGuiPass::BeginFrame() { m_Handle.BeginFrame(); }

void ImGuiPass::HandleEvent(const SDL_Event& event) { m_Handle.HandleEvent(event); }

void ImGuiPass::DrawSettingPanel() {
    ImGui::Begin("Settings");

    ImGui::Text("%s, %dx%d", m_GPUName.c_str(), static_cast<uint32_t>(ImGui::GetIO().DisplaySize.x),
                static_cast<uint32_t>(ImGui::GetIO().DisplaySize.y));
    ImGui::Text("(%s) %.3f ms/frame (%d FPS)", m_APIName.c_str(), ImGui::GetIO().DeltaTime * 1000.0f,
                static_cast<uint32_t>(ImGui::GetIO().Framerate));

    ImGui::End();
}