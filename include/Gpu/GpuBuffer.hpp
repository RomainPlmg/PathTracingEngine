#pragma once

#include <SDL3/SDL.h>

#include <cstdint>
#include <string>

class GpuDevice;

class GpuBuffer {
   public:
    GpuBuffer(const GpuDevice& device, uint32_t size, SDL_GPUBufferUsageFlags usage);
    ~GpuBuffer();

    GpuBuffer(const GpuBuffer&) = delete;
    GpuBuffer& operator=(const GpuBuffer&) = delete;
    GpuBuffer(GpuBuffer&& other) noexcept;
    GpuBuffer& operator=(GpuBuffer&& other) noexcept;

    [[nodiscard]] SDL_GPUBuffer* GetHandle() const { return m_Handle; }
    [[nodiscard]] uint32_t GetSize() const { return m_Size; }

    void SetName(const std::string& name) const;

   private:
    SDL_GPUDevice* m_Device = nullptr;
    SDL_GPUBuffer* m_Handle = nullptr;
    uint32_t m_Size = 0;
};