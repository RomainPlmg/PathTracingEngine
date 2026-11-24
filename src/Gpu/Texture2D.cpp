#include "Texture2D.hpp"

#include "GpuDevice.hpp"
#include "SdlError.hpp"

Texture2D::Texture2D(const GpuDevice& device, const uint32_t width, const uint32_t height,
                     SDL_GPUTextureUsageFlags usage, const SDL_GPUTextureFormat format)
    : m_Device(device) {
    m_Info.type = SDL_GPU_TEXTURETYPE_2D;
    m_Info.format = format;
    m_Info.usage = usage;
    m_Info.width = width;
    m_Info.height = height;
    m_Info.layer_count_or_depth = 1;
    m_Info.num_levels = 1;
    m_Info.sample_count = SDL_GPU_SAMPLECOUNT_1;
    m_Info.props = 0;

    m_Handle = SDL_CreateGPUTexture(device.GetHandle(), &m_Info);
    if (!m_Handle) {
        ThrowSdlError("SDL_CreateGPUTexture failed");
    }
}

Texture2D::Texture2D(const GpuDevice& device, const SDL_GPUTextureCreateInfo& info)
    : m_Device(device), m_Handle(SDL_CreateGPUTexture(device.GetHandle(), &info)), m_Info(info) {}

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

void Texture2D::Resize(uint32_t width, uint32_t height) {
    if (width == m_Info.width && height == m_Info.height) {
        return;
    }

    SDL_GPUTextureCreateInfo info = m_Info;
    info.width = width;
    info.height = height;

    SDL_GPUTexture* newHandle = SDL_CreateGPUTexture(m_Device.GetHandle(), &info);
    if (!m_Handle) {
        ThrowSdlError("SDL_CreateGPUTexture failed");
    }

    SDL_ReleaseGPUTexture(m_Device.GetHandle(), m_Handle);
    m_Handle = newHandle;
    m_Info = info;
}