#include "GpuBuffer.hpp"

#include "GpuDevice.hpp"
#include "Log.hpp"
#include "SdlError.hpp"

GpuBuffer::GpuBuffer(const GpuDevice& device, uint32_t size, SDL_GPUBufferUsageFlags usage)
    : m_Device(device.GetHandle()), m_Size(size) {
    SDL_GPUBufferCreateInfo info{};
    info.usage = usage;
    info.size = size;

    m_Handle = SDL_CreateGPUBuffer(m_Device, &info);
    if (!m_Handle) {
        ThrowSdlError("SDL_CreateGPUBuffer failed");
    }

    LOG_DEBUG("GpuBuffer created");
}

GpuBuffer::~GpuBuffer() {
    if (m_Handle) {
        SDL_ReleaseGPUBuffer(m_Device, m_Handle);
    }

    LOG_DEBUG("GpuBuffer destroyed");
}

GpuBuffer::GpuBuffer(GpuBuffer&& other) noexcept
    : m_Device(std::exchange(other.m_Device, nullptr)),
      m_Handle(std::exchange(other.m_Handle, nullptr)),
      m_Size(other.m_Size) {}

GpuBuffer& GpuBuffer::operator=(GpuBuffer&& other) noexcept {
    if (this != &other) {
        if (m_Handle && m_Device) {
            SDL_ReleaseGPUBuffer(m_Device, m_Handle);
        }
        m_Device = std::exchange(other.m_Device, nullptr);
        m_Handle = std::exchange(other.m_Handle, nullptr);
        m_Size = other.m_Size;
    }
    return *this;
}

void GpuBuffer::SetName(const std::string& name) const {
    if (m_Handle) {
        SDL_SetGPUBufferName(m_Device, m_Handle, name.c_str());
    }
}