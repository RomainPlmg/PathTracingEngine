#include "Texture2D.hpp"

#include "GpuDevice.hpp"

Texture2D::Texture2D(const GpuDevice& device, uint32_t width, uint32_t height, SDL_GPUTextureUsageFlags usage,
                     SDL_GPUTextureFormat format)
    : m_Device(device), m_Width(width), m_Height(height) {
    SDL_GPUTextureCreateInfo info{
        .type = SDL_GPU_TEXTURETYPE_2D,
        .format = format,
        .usage = usage,
        .width = width,
        .height = height,
        .layer_count_or_depth = 1,
        .num_levels = 1,
        .sample_count = SDL_GPU_SAMPLECOUNT_1,
        .props = 0,
    };

    m_Handle = SDL_CreateGPUTexture(device.GetHandle(), &info);
}

Texture2D::Texture2D(const GpuDevice& device, SDL_GPUTextureCreateInfo info)
    : m_Device(device),
      m_Handle(SDL_CreateGPUTexture(device.GetHandle(), &info)),
      m_Width(info.width),
      m_Height(info.height) {}

Texture2D::~Texture2D() {
    if (m_Handle) {
        SDL_ReleaseGPUTexture(m_Device.GetHandle(), m_Handle);
    }
}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
    if (this != &other) {
        if (m_Handle) {
            SDL_ReleaseGPUTexture(m_Device.GetHandle(), m_Handle);
        }
        m_Handle = other.m_Handle;
        other.m_Handle = nullptr;
    }
    return *this;
}
