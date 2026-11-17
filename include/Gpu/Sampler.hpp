#pragma once

#include <SDL3/SDL_gpu.h>

class GpuDevice;

class Sampler {
   public:
    Sampler(const GpuDevice& device);
    Sampler(const GpuDevice& device, SDL_GPUSamplerCreateInfo info);

    [[nodiscard]] SDL_GPUSampler* GetHandle() const { return m_Handle; }

   private:
    SDL_GPUSampler* m_Handle = nullptr;
};