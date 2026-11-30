#pragma once

#include <cstdint>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "ComputePipeline.hpp"
#include "GpuBuffer.hpp"
#include "RenderPass.hpp"
#include "Texture2D.hpp"

class GpuDevice;
class Window;

class PathTracingPass final : public RenderPass {
   public:
    struct Settings {
        uint32_t maxBounces = 8;
        uint32_t raysPerPixel = 1;
    };

    PathTracingPass(const GpuDevice& device, uint32_t width, uint32_t height);

    void Prepare(UploadQueue& uploads, const FrameData& data) override;

    void Execute(Frame& frame, const FrameData& data) override;

    void OnResize(uint32_t width, uint32_t height) override;

    [[nodiscard]] const Texture2D& GetCanvas() const { return m_Canvas; }
    [[nodiscard]] Settings& GetSettings() { return m_Settings; }

   private:
    const GpuDevice& m_Device;
    Texture2D m_Canvas;
    Settings m_Settings;
    std::unique_ptr<ComputePipeline> m_Pipeline;
    GpuBuffer m_Spheres;
    GpuBuffer m_Vertices;
    GpuBuffer m_Indices;
    GpuBuffer m_Materials;
    std::vector<SDL_GPUBuffer*> m_Buffers;
    uint64_t m_UploadedVersion = 0;
};