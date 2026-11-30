#include "ImGuiPass.hpp"

#include <imgui.h>

#include "GpuDevice.hpp"
#include "Window.hpp"

static void SetupStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 8.0f;
    s.ChildRounding = 6.0f;
    s.FrameRounding = 5.0f;
    s.PopupRounding = 6.0f;
    s.ScrollbarRounding = 9.0f;
    s.GrabRounding = 5.0f;
    s.TabRounding = 5.0f;
    s.AntiAliasedLines = true;
    s.AntiAliasedFill = true;
    s.CircleTessellationMaxError = 0.2f;
    s.HoverDelayNormal = 0.4f;
    s.WindowMenuButtonPosition = ImGuiDir_None;

    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->AddFontFromFileTTF("assets/font/JetBrainsMono-SemiBold.ttf");
    ImGui::GetStyle().FontSizeBase = 16.0f;
}

ImGuiPass::ImGuiPass(const Window& window, const GpuDevice& device) : m_Handle(window.GetHandle(), device) {
    SetupStyle();
}

bool ImGuiPass::Draw() {
    bool update = false;
    m_Handle.BeginFrame();
    for (auto& panel : m_Panels) {
        update |= panel->Draw();
    }

    return update;
}

void ImGuiPass::HandleEvent(const SDL_Event& event) { m_Handle.HandleEvent(event); }