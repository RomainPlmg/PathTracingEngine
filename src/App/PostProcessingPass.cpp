#include "PostProcessingPass.hpp"

#include <array>

#include "ComputeEncoder.hpp"
#include "FrameData.hpp"
#include "Log.hpp"

PostProcessingPass::PostProcessingPass(const GpuDevice& device, const Texture2D& input, uint32_t width, uint32_t height)
    : m_Input(input),
      m_Canvas(
          device, width, height,
          SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_WRITE,
          SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM) {
    m_Pipeline = std::make_unique<ComputePipeline>(device, "./shaders/PostProcessing.spv", "PostProcessMain");
}

void PostProcessingPass::Execute(Frame& frame, const FrameData& /*data*/) {
    SDL_GPUStorageTextureReadWriteBinding canvaBinding{};
    canvaBinding.texture = m_Canvas.GetHandle();

    std::array<SDL_GPUTexture*, 1> textures = {m_Input.GetHandle()};

    ComputeEncoder encoder(frame, std::span(&canvaBinding, 1));
    encoder.BindPipeline(*m_Pipeline);
    encoder.PushUniform(0, m_Settings);
    encoder.BindStorageTextures(0, textures);
    encoder.DispatchThreads(m_Canvas.GetWidth(), m_Canvas.GetHeight());
}

void PostProcessingPass::OnResize(uint32_t width, uint32_t height) { m_Canvas.Resize(width, height); }