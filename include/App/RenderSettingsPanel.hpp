#pragma once

#include "Panel.hpp"
#include "PathTracingPass.hpp"
#include "Renderer.hpp"
#include "ToneMappingPass.hpp"

class RenderSettingsPanel final : public Panel {
   public:
    RenderSettingsPanel(const Renderer::Stats& rs, PathTracingPass::Settings& pt, ToneMappingPass::Settings& tm);

    void Draw() override;

   private:
    const Renderer::Stats& m_RS;
    PathTracingPass::Settings& m_PT;
    ToneMappingPass::Settings& m_TM;
};