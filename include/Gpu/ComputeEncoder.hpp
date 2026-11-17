#pragma once

#include <SDL3/SDL_gpu.h>

#include <cstdint>
#include <span>

class Frame;
class ComputePipeline;

class ComputeEncoder {
   public:
    ComputeEncoder(Frame& frame, std::span<const SDL_GPUStorageTextureReadWriteBinding> writeTextures,
                   std::span<const SDL_GPUStorageBufferReadWriteBinding> writeBuffers = {});
    ~ComputeEncoder();

    ComputeEncoder(const ComputeEncoder&) = delete;
    ComputeEncoder& operator=(const ComputeEncoder&) = delete;
    ComputeEncoder(ComputeEncoder&&) = delete;
    ComputeEncoder& operator=(ComputeEncoder&&) = delete;

    void BindPipeline(const ComputePipeline& pipeline);

    void BindStorageTextures(uint32_t firstSlot, std::span<SDL_GPUTexture* const> textures);
    void BindStorageBuffers(uint32_t firstSlot, std::span<SDL_GPUBuffer* const> buffers);
    void BindSamplers(uint32_t firstSlot, std::span<const SDL_GPUTextureSamplerBinding> samplers);

    template <typename T>
    void PushUniform(uint32_t slot, const T& data) {
        SDL_PushGPUComputeUniformData(m_CommandBuffer, slot, &data, sizeof(T));
    }

    void Dispatch(uint32_t groupsX, uint32_t groupsY = 1, uint32_t groupsZ = 1) const;
    void DispatchThreads(uint32_t threadsX, uint32_t threadsY = 1, uint32_t threadsZ = 1) const;

    [[nodiscard]] SDL_GPUComputePass* GetHandle() const noexcept { return m_Pass; }

   private:
    SDL_GPUCommandBuffer* m_CommandBuffer = nullptr;
    SDL_GPUComputePass* m_Pass = nullptr;
    const ComputePipeline* m_Pipeline = nullptr;
};
