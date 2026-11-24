#include "PathTracingPass.hpp"

#include <SDL3/SDL.h>

#include "ComputeEncoder.hpp"
#include "Data.hpp"
#include "FrameData.hpp"
#include "GpuDevice.hpp"

PathTracingPass::PathTracingPass(const GpuDevice& device, uint32_t width, uint32_t height)
    : m_Canvas(device, width, height,
               SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET |
                   SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_READ | SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_WRITE) {
    ComputeShaderInfo shaderInfo{};
    shaderInfo.storageTextures = 1;
    shaderInfo.uniformBuffers = 2;
    shaderInfo.threadcountX = 16;
    shaderInfo.threadcountY = 16;

    m_Pipeline = std::make_unique<ComputePipeline>(device, "./assets/shaders/PathTracing.dxil", shaderInfo);
}

void PathTracingPass::Execute(Frame& frame, const FrameData& data) {
    SDL_GPUStorageTextureReadWriteBinding canvaBinding{};
    canvaBinding.texture = m_Canvas.GetHandle();

    ComputeEncoder encoder(frame, std::span(&canvaBinding, 1));
    encoder.BindPipeline(*m_Pipeline);
    encoder.PushUniform(0, data.Get<CameraUniforms>());
    encoder.PushUniform(1, data.Get<FrameUniforms>());
    encoder.DispatchThreads(m_Canvas.GetWidth(), m_Canvas.GetHeight());
}

void PathTracingPass::OnResize(uint32_t width, uint32_t height) {
    m_Canvas.Resize(width, height);
}