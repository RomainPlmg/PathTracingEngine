#pragma once

#include "Panel.hpp"
#include "PathTracingPass.hpp"
#include "Renderer.hpp"
#include "PostProcessingPass.hpp"

class RenderSettingsPanel final : public Panel {
   public:
    RenderSettingsPanel(const Renderer::Stats& rs, PathTracingPass::Settings& pt, PostProcessingPass::Settings& pp);

    bool Draw() override;

   private:
    const Renderer::Stats& m_RS;
    PathTracingPass::Settings& m_PT;
    PostProcessingPass::Settings& m_PP;
};