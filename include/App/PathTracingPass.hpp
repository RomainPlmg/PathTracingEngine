#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <memory>

#include "Camera.hpp"
#include "ComputePipeline.hpp"
#include "RenderPass.hpp"
#include "Texture2D.hpp"

class Window;

class PathTracingPass final : public RenderPass {
   public:
    PathTracingPass(const GpuDevice& device, uint32_t width, uint32_t height);

    void Execute(Frame& frame, const FrameData& data) override;

    void OnResize(uint32_t width, uint32_t height) override;

    [[nodiscard]] const Texture2D& GetCanva() const { return m_Canvas; }

   private:
    Texture2D m_Canvas;
    std::unique_ptr<ComputePipeline> m_Pipeline;
};