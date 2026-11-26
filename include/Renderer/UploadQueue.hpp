#pragma once

#include <cstdint>
#include <span>
#include <vector>

#include "SDL3/SDL_gpu.h"

class GpuDevice;
class GpuBuffer;

class UploadQueue {
   public:
    UploadQueue(const GpuDevice& device, uint32_t capacity);
    ~UploadQueue();

    template <typename T>
    void Upload(const GpuBuffer& dst, std::span<const T> data, uint32_t dstOffset = 0) {
        Upload(dst, std::as_bytes(data), dstOffset);
    }

    template <typename T>
    void Upload(const GpuBuffer& dst, const T& value, uint32_t dstOffset = 0) {
        Upload(dst, std::span(&value, 1), dstOffset);
    }

    void Upload(const GpuBuffer& dst, std::span<const std::byte> bytes, uint32_t dstOffset = 0);
    void Flush(SDL_GPUCommandBuffer* cmd);

   private:
    struct Pending {
        SDL_GPUBuffer* dst;
        uint32_t srcOffset;
        uint32_t dstOffset;
        uint32_t size;
    };

    SDL_GPUDevice* m_Device = nullptr;
    SDL_GPUTransferBuffer* m_Staging = nullptr;
    std::byte* m_Mapped = nullptr;
    uint32_t m_Capacity = 0;
    uint32_t m_Head = 0;
    std::vector<Pending> m_Pending;
};