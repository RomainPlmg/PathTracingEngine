#pragma once

#include <memory>

#include "ComputePipeline.hpp"
#include "RenderPass.hpp"
#include "Texture2D.hpp"

class GpuDevice;

class ToneMappingPass final : public RenderPass {
   public:
    ToneMappingPass(const GpuDevice& device, const Texture2D& input, uint32_t width, uint32_t height);

    void Execute(Frame& frame, const FrameData& data) override;

    void OnResize(uint32_t width, uint32_t height) override;

    [[nodiscard]] const Texture2D& GetCanvas() const { return m_Canvas; }

   private:
    const Texture2D& m_Input;
    Texture2D m_Canvas;
    std::unique_ptr<ComputePipeline> m_Pipeline;
};