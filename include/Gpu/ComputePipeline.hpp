#pragma once

#include <SDL3/SDL_gpu.h>

#include <cstdint>
#include <filesystem>
#include <string_view>

class GpuDevice;

// Immutable GPU state object (shader + resource layout). Created once, used by
// a ComputeEncoder each frame. Owns nothing frame-related.
class ComputePipeline {
   public:
    ComputePipeline(const GpuDevice& device, const std::filesystem::path& shaderPath, std::string_view entryPoint);
    ~ComputePipeline();

    ComputePipeline(const ComputePipeline&) = delete;
    ComputePipeline& operator=(const ComputePipeline&) = delete;
    ComputePipeline(ComputePipeline&& other) noexcept;
    ComputePipeline& operator=(ComputePipeline&&) noexcept = delete;

    [[nodiscard]] SDL_GPUComputePipeline* GetHandle() const noexcept { return m_Handle; }
    [[nodiscard]] uint32_t GetThreadCountX() const noexcept { return m_ThreadCountX; }
    [[nodiscard]] uint32_t GetThreadCountY() const noexcept { return m_ThreadCountY; }
    [[nodiscard]] uint32_t GetThreadCountZ() const noexcept { return m_ThreadCountZ; }

   private:
    const GpuDevice& m_Device;
    SDL_GPUComputePipeline* m_Handle = nullptr;
    uint32_t m_ThreadCountX = 1;
    uint32_t m_ThreadCountY = 1;
    uint32_t m_ThreadCountZ = 1;
};
