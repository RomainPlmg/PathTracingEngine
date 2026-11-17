#include "ComputeEncoder.hpp"

#include <cassert>
#include <stdexcept>

#include "ComputePipeline.hpp"
#include "Frame.hpp"
#include "Log.hpp"

namespace {
constexpr uint32_t DivRoundUp(uint32_t value, uint32_t divisor) { return (value + divisor - 1) / divisor; }
}  // namespace

ComputeEncoder::ComputeEncoder(Frame& frame, std::span<const SDL_GPUStorageTextureReadWriteBinding> writeTextures,
                               std::span<const SDL_GPUStorageBufferReadWriteBinding> writeBuffers)
    : m_CommandBuffer(frame.GetCommandBuffer()),
      m_Pass(SDL_BeginGPUComputePass(m_CommandBuffer, writeTextures.data(), static_cast<Uint32>(writeTextures.size()),
                                     writeBuffers.data(), static_cast<Uint32>(writeBuffers.size()))) {
    if (!m_Pass) {
        LOG_ERROR("{}", SDL_GetError());
        throw std::runtime_error("Fail to begin compute pass.");
    }
}

ComputeEncoder::~ComputeEncoder() { SDL_EndGPUComputePass(m_Pass); }

void ComputeEncoder::BindPipeline(const ComputePipeline& pipeline) {
    SDL_BindGPUComputePipeline(m_Pass, pipeline.GetHandle());
    m_Pipeline = &pipeline;
}

void ComputeEncoder::BindStorageTextures(uint32_t firstSlot, std::span<SDL_GPUTexture* const> textures) {
    SDL_BindGPUComputeStorageTextures(m_Pass, firstSlot, textures.data(), static_cast<Uint32>(textures.size()));
}

void ComputeEncoder::BindStorageBuffers(uint32_t firstSlot, std::span<SDL_GPUBuffer* const> buffers) {
    SDL_BindGPUComputeStorageBuffers(m_Pass, firstSlot, buffers.data(), static_cast<Uint32>(buffers.size()));
}

void ComputeEncoder::BindSamplers(uint32_t firstSlot, std::span<const SDL_GPUTextureSamplerBinding> samplers) {
    SDL_BindGPUComputeSamplers(m_Pass, firstSlot, samplers.data(), static_cast<Uint32>(samplers.size()));
}

void ComputeEncoder::Dispatch(uint32_t groupsX, uint32_t groupsY, uint32_t groupsZ) const {
    SDL_DispatchGPUCompute(m_Pass, groupsX, groupsY, groupsZ);
}

void ComputeEncoder::DispatchThreads(uint32_t threadsX, uint32_t threadsY, uint32_t threadsZ) const {
    assert(m_Pipeline && "BindPipeline must be called before DispatchThreads");
    Dispatch(DivRoundUp(threadsX, m_Pipeline->GetThreadCountX()), DivRoundUp(threadsY, m_Pipeline->GetThreadCountY()),
             DivRoundUp(threadsZ, m_Pipeline->GetThreadCountZ()));
}
