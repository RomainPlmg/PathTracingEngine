#pragma once

#include <SDL3/SDL_gpu.h>

class GpuDevice;

class Texture2D {
   public:
    Texture2D(const GpuDevice& device, uint32_t width, uint32_t height, SDL_GPUTextureUsageFlags usage,
              SDL_GPUTextureFormat format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
    Texture2D(const GpuDevice& device, const SDL_GPUTextureCreateInfo& info);

    ~Texture2D();
    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;
    Texture2D(Texture2D&&) noexcept = default;
    Texture2D& operator=(Texture2D&&) noexcept;

    [[nodiscard]] SDL_GPUTexture* GetHandle() const noexcept { return m_Handle; }
    [[nodiscard]] uint32_t GetWidth() const noexcept { return m_Info.width; }
    [[nodiscard]] uint32_t GetHeight() const noexcept { return m_Info.height; }

    void Resize(uint32_t width, uint32_t height);

   private:
    SDL_GPUDevice* m_Device = nullptr;
    SDL_GPUTexture* m_Handle = nullptr;
    SDL_GPUTextureCreateInfo m_Info{};
};