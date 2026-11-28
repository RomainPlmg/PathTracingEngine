#include "RenderSettingsPanel.hpp"

#include "imgui.h"

RenderSettingsPanel::RenderSettingsPanel(const Renderer::Stats& rs, PathTracingPass::Settings& pt,
                                         PostProcessingPass::Settings& pp)
    : m_RS(rs), m_PT(pt), m_PP(pp) {}

bool RenderSettingsPanel::Draw() {
    bool update = false;

    ImGui::Begin("Settings");

    ImGui::Text("%s, %dx%d", m_RS.gpuName.c_str(), static_cast<uint32_t>(m_RS.width),
                static_cast<uint32_t>(m_RS.height));
    ImGui::Text("(%s) %.3f ms/frame (%d FPS)", m_RS.apiName.c_str(), m_RS.dt * 1000.0f,
                static_cast<uint32_t>(m_RS.fps));

    if (ImGui::CollapsingHeader("Path Tracing")) {
        update |= ImGui::SliderInt("Max Bounces", reinterpret_cast<int*>(&m_PT.maxBounces), 1, 32);
        update |= ImGui::SliderInt("Rays Per Pixel", reinterpret_cast<int*>(&m_PT.raysPerPixel), 1, 32);
    }

    if (ImGui::CollapsingHeader("Post Processing")) {
        ImGui::SliderFloat("Exposure", &m_PP.exposure, 0.01f, 1.0f);
        ImGui::Checkbox("Tone Mapping", reinterpret_cast<bool*>(&m_PP.tonemap));
    }

    ImGui::End();

    return update;
}