#include "ImGuiPass.hpp"

#include <imgui.h>

#include "GpuDevice.hpp"
#include "Window.hpp"

static void SetupStyle() {
    ImGuiStyle& s = ImGui::GetStyle();

    s.WindowPadding = ImVec2(14, 12);
    s.FramePadding = ImVec2(10, 6);
    s.ItemSpacing = ImVec2(10, 8);
    s.ItemInnerSpacing = ImVec2(8, 6);
    s.IndentSpacing = 18.0f;
    s.ScrollbarSize = 12.0f;
    s.GrabMinSize = 12.0f;

    s.WindowRounding = 8.0f;
    s.ChildRounding = 6.0f;
    s.FrameRounding = 5.0f;
    s.PopupRounding = 6.0f;
    s.ScrollbarRounding = 9.0f;
    s.GrabRounding = 5.0f;
    s.TabRounding = 5.0f;

    s.WindowBorderSize = 0.0f;
    s.FrameBorderSize = 0.0f;
    s.PopupBorderSize = 1.0f;
    s.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    s.SeparatorTextBorderSize = 2.0f;
    s.SeparatorTextPadding = ImVec2(20, 4);
    s.TabBarOverlineSize = 2.0f;

    s.AntiAliasedLines = true;
    s.AntiAliasedFill = true;
    s.CircleTessellationMaxError = 0.2f;
    s.HoverDelayNormal = 0.4f;
    s.WindowMenuButtonPosition = ImGuiDir_None;

    const ImVec4 accent = ImVec4(0.35f, 0.55f, 1.00f, 1.00f);
    const ImVec4 accentHover = ImVec4(0.45f, 0.65f, 1.00f, 1.00f);
    const ImVec4 accentDim = ImVec4(0.35f, 0.55f, 1.00f, 0.35f);
    const ImVec4 bg0 = ImVec4(0.07f, 0.07f, 0.09f, 1.00f);
    const ImVec4 bg1 = ImVec4(0.10f, 0.10f, 0.13f, 1.00f);
    const ImVec4 bg2 = ImVec4(0.15f, 0.15f, 0.19f, 1.00f);
    const ImVec4 bg3 = ImVec4(0.21f, 0.21f, 0.27f, 1.00f);

    ImVec4* c = s.Colors;
    c[ImGuiCol_Text] = ImVec4(0.92f, 0.93f, 0.96f, 1.00f);
    c[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.52f, 0.58f, 1.00f);
    c[ImGuiCol_WindowBg] = bg0;
    c[ImGuiCol_ChildBg] = bg1;
    c[ImGuiCol_PopupBg] = ImVec4(0.09f, 0.09f, 0.12f, 0.98f);
    c[ImGuiCol_Border] = ImVec4(1, 1, 1, 0.08f);
    c[ImGuiCol_FrameBg] = bg2;
    c[ImGuiCol_FrameBgHovered] = bg3;
    c[ImGuiCol_FrameBgActive] = ImVec4(0.26f, 0.26f, 0.34f, 1.00f);
    c[ImGuiCol_TitleBg] = bg0;
    c[ImGuiCol_TitleBgActive] = bg1;
    c[ImGuiCol_TitleBgCollapsed] = bg0;
    c[ImGuiCol_MenuBarBg] = bg1;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = bg3;
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.30f, 0.38f, 1);
    c[ImGuiCol_ScrollbarGrabActive] = accent;
    c[ImGuiCol_CheckMark] = accent;
    c[ImGuiCol_SliderGrab] = accent;
    c[ImGuiCol_SliderGrabActive] = accentHover;
    c[ImGuiCol_Button] = bg3;
    c[ImGuiCol_ButtonHovered] = accentDim;
    c[ImGuiCol_ButtonActive] = accent;
    c[ImGuiCol_Header] = ImVec4(0.35f, 0.55f, 1.0f, 0.18f);
    c[ImGuiCol_HeaderHovered] = ImVec4(0.35f, 0.55f, 1.0f, 0.30f);
    c[ImGuiCol_HeaderActive] = ImVec4(0.35f, 0.55f, 1.0f, 0.45f);
    c[ImGuiCol_Separator] = ImVec4(1, 1, 1, 0.10f);
    c[ImGuiCol_SeparatorHovered] = accent;
    c[ImGuiCol_SeparatorActive] = accentHover;
    c[ImGuiCol_ResizeGrip] = ImVec4(1, 1, 1, 0.05f);
    c[ImGuiCol_ResizeGripHovered] = accentDim;
    c[ImGuiCol_ResizeGripActive] = accent;
    c[ImGuiCol_Tab] = bg1;
    c[ImGuiCol_TabHovered] = accentDim;
    c[ImGuiCol_TabSelected] = bg3;
    c[ImGuiCol_TabSelectedOverline] = accent;
    c[ImGuiCol_TabDimmed] = bg1;
    c[ImGuiCol_TabDimmedSelected] = bg2;
    c[ImGuiCol_PlotLines] = accent;
    c[ImGuiCol_PlotLinesHovered] = ImVec4(1.0f, 0.6f, 0.3f, 1.0f);
    c[ImGuiCol_PlotHistogram] = accent;
    c[ImGuiCol_TextSelectedBg] = accentDim;
    c[ImGuiCol_TextLink] = accentHover;
    c[ImGuiCol_NavCursor] = accent;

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
        update = panel->Draw();
    }

    return update;
}

void ImGuiPass::HandleEvent(const SDL_Event& event) { m_Handle.HandleEvent(event); }