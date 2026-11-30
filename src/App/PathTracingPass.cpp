#include "PathTracingPass.hpp"

#include <SDL3/SDL.h>

#include <cstdint>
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
               SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_SIMULTANEOUS_READ_WRITE | SDL_GPU_TEXTUREUSAGE_COMPUTE_STORAGE_READ,
               SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT),
      m_Spheres(device, sizeof(Sphere), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ),
      m_Vertices(device, sizeof(Vertex), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ),
      m_Indices(device, sizeof(uint32_t), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ),
      m_Materials(device, sizeof(Material), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ) {
    m_Pipeline = std::make_unique<ComputePipeline>(device, "./shaders/PathTracing.spv", "PathTraceMain");
}

void PathTracingPass::Prepare(UploadQueue& uploads, const FrameData& data) {
    const auto& scene = data.Get<Scene>();
    if (scene.GetVersion() == m_UploadedVersion) {
        return;
    }

    const auto sphereBytes = std::as_bytes(scene.GetSpheres());
    const auto verticesBytes = std::as_bytes(scene.GetVertices());
    const auto indicesBytes = std::as_bytes(scene.GetIndices());
    const auto materialBytes = std::as_bytes(scene.GetMaterials());
    if (sphereBytes.size() > m_Spheres.GetSize()) {
        m_Spheres =
            GpuBuffer(m_Device, static_cast<uint32_t>(sphereBytes.size()), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    }
    if (verticesBytes.size() > m_Vertices.GetSize()) {
        m_Vertices =
            GpuBuffer(m_Device, static_cast<uint32_t>(verticesBytes.size()), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    }
    if (indicesBytes.size() > m_Indices.GetSize()) {
        m_Indices =
            GpuBuffer(m_Device, static_cast<uint32_t>(indicesBytes.size()), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    }
    if (materialBytes.size() > m_Materials.GetSize()) {
        m_Materials =
            GpuBuffer(m_Device, static_cast<uint32_t>(materialBytes.size()), SDL_GPU_BUFFERUSAGE_COMPUTE_STORAGE_READ);
    }

    if (!sphereBytes.empty()) {
        uploads.Upload(m_Spheres, sphereBytes);
    }
    if (!verticesBytes.empty()) {
        uploads.Upload(m_Vertices, verticesBytes);
    }
    if (!indicesBytes.empty()) {
        uploads.Upload(m_Indices, indicesBytes);
    }
    if (!materialBytes.empty()) {
        uploads.Upload(m_Materials, materialBytes);
    }

    m_Buffers.clear();
    m_Buffers.push_back(m_Spheres.GetHandle());
    m_Buffers.push_back(m_Vertices.GetHandle());
    m_Buffers.push_back(m_Indices.GetHandle());
    m_Buffers.push_back(m_Materials.GetHandle());
    m_UploadedVersion = scene.GetVersion();
}

void PathTracingPass::Execute(Frame& frame, const FrameData& data) {
    SDL_GPUStorageTextureReadWriteBinding canvaBinding{};
    canvaBinding.texture = m_Canvas.GetHandle();

    ComputeEncoder encoder(frame, std::span(&canvaBinding, 1));
    encoder.BindPipeline(*m_Pipeline);
    encoder.PushUniform(0, data.Get<CameraUniforms>());
    encoder.PushUniform(1, data.Get<FrameUniforms>());
    encoder.PushUniform(2, data.Get<Scene>().GetSettings());
    encoder.PushUniform(3, m_Settings);
    encoder.BindStorageBuffers(0, m_Buffers);
    encoder.DispatchThreads(m_Canvas.GetWidth(), m_Canvas.GetHeight());
}

void PathTracingPass::OnResize(uint32_t width, uint32_t height) { m_Canvas.Resize(width, height); }