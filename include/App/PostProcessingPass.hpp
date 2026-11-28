#pragma once

#include <cstdint>
#include <memory>

#include "ComputePipeline.hpp"
#include "RenderPass.hpp"
#include "Texture2D.hpp"

class GpuDevice;

class PostProcessingPass final : public RenderPass {
   public:
    struct alignas(16) Settings {
        float exposure = 0.6f;
        uint32_t tonemap = true;
    };

    PostProcessingPass(const GpuDevice& device, const Texture2D& input, uint32_t width, uint32_t height);

    void Execute(Frame& frame, const FrameData& data) override;

    void OnResize(uint32_t width, uint32_t height) override;

    [[nodiscard]] const Texture2D& GetCanvas() const { return m_Canvas; }
    [[nodiscard]] Settings& GetSettings() { return m_Settings; }

   private:
    const Texture2D& m_Input;
    Texture2D m_Canvas;
    Settings m_Settings;
    std::unique_ptr<ComputePipeline> m_Pipeline;
};