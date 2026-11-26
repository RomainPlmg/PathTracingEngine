#include "PathTracingPass.hpp"

#include <SDL3/SDL.h>

#include <glm/glm.hpp>

#include "ComputeEncoder.hpp"
#include "Data.hpp"
#include "FrameData.hpp"
#include "GpuDevice.hpp"
#include "SDL3/SDL_gpu.h"
#include "Scene.hpp"
#include "UploadQueue.hpp"

PathTracingPass::PathTracingPass(const GpuDevice& device, uint32_t width, uint32_t height)
    : m_Device(device),
      m_Canvas(device, width, height,
               SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET |
                   SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_SIMULTANEOUS_READ_WRITE,
               SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT),
      m_Spheres(device, 4, SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ) {
    m_Pipeline = std::make_unique<ComputePipeline>(device, "./shaders/PathTracing.spv", "PathTraceMain");
}

void PathTracingPass::Prepare(UploadQueue& uploads, const FrameData& data) {
    const auto& scene = data.Get<Scene>();
    if (scene.GetVersion() == m_UploadedVersion) {
        return;
    }

    const auto bytes = std::as_bytes(scene.GetSpheres());
    if (bytes.size() > m_Spheres.GetSize()) {
        m_Spheres = GpuBuffer(m_Device, static_cast<uint32_t>(bytes.size()), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    }

    if (!bytes.empty()) {
        uploads.Upload(m_Spheres, bytes);
    }

    m_SphereCount = static_cast<uint32_t>(scene.GetSpheres().size());
    m_UploadedVersion = scene.GetVersion();
}

void PathTracingPass::Execute(Frame& frame, const FrameData& data) {
    SDL_GPUStorageTextureReadWriteBinding canvaBinding{};
    canvaBinding.texture = m_Canvas.GetHandle();

    SDL_GPUBuffer* buffers[] = {m_Spheres.GetHandle()};

    ComputeEncoder encoder(frame, std::span(&canvaBinding, 1));
    encoder.BindPipeline(*m_Pipeline);
    encoder.PushUniform(0, data.Get<CameraUniforms>());
    encoder.PushUniform(1, data.Get<FrameUniforms>());
    encoder.BindStorageBuffers(0, buffers);
    encoder.DispatchThreads(m_Canvas.GetWidth(), m_Canvas.GetHeight());
}

void PathTracingPass::OnResize(uint32_t width, uint32_t height) { m_Canvas.Resize(width, height); }