#include "UploadQueue.hpp"

#include <cassert>
#include <cstring>
#include <stdexcept>

#include "GpuBuffer.hpp"
#include "GpuDevice.hpp"
#include "SdlError.hpp"

UploadQueue::UploadQueue(const GpuDevice& device, uint32_t capacity)
    : m_Device(device.GetHandle()), m_Capacity(capacity) {
    SDL_GPUTransferBufferCreateInfo info{};
    info.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
    info.size = m_Capacity;

    m_Staging = SDL_CreateGPUTransferBuffer(m_Device, &info);
    if (!m_Staging) {
        ThrowSdlError("SDL_CreateGPUTransferBuffer failed");
    }
}

UploadQueue::~UploadQueue() { SDL_ReleaseGPUTransferBuffer(m_Device, m_Staging); }

void UploadQueue::Upload(const GpuBuffer& dst, std::span<const std::byte> bytes, uint32_t dstOffset) {
    const auto size = static_cast<uint32_t>(bytes.size_bytes());
    assert(dstOffset + size <= dst.GetSize());

    if (m_Head + size > m_Capacity) {
        throw std::runtime_error("Upload Queue: Staging buffer overflow!");
    }

    if (!m_Mapped) {
        m_Mapped = static_cast<std::byte*>(SDL_MapGPUTransferBuffer(m_Device, m_Staging, true));
    }

    std::memcpy(m_Mapped + m_Head, bytes.data(), size);
    m_Pending.push_back({
        .dst = dst.GetHandle(),
        .srcOffset = m_Head,
        .dstOffset = dstOffset,
        .size = size,
    });

    m_Head = (m_Head + size + 15u) & ~15u;
}

void UploadQueue::Flush(SDL_GPUCommandBuffer* cmd) {
    if (m_Pending.empty()) {
        return;
    }

    SDL_UnmapGPUTransferBuffer(m_Device, m_Staging);
    m_Mapped = nullptr;

    SDL_GPUCopyPass* pass = SDL_BeginGPUCopyPass(cmd);
    for (const auto& p : m_Pending) {
        SDL_GPUTransferBufferLocation src{
            .transfer_buffer = m_Staging,
            .offset = p.srcOffset,
        };

        SDL_GPUBufferRegion region{
            .buffer = p.dst,
            .offset = p.dstOffset,
            .size = p.size,
        };

        SDL_UploadToGPUBuffer(pass, &src, &region, false);
    }

    SDL_EndGPUCopyPass(pass);

    m_Pending.clear();
    m_Head = 0;
}
