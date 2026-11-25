#include "ComputePipeline.hpp"

#include <SDL3_shadercross/SDL_shadercross.h>

#include <stdexcept>
#include <utility>

#include "GpuDevice.hpp"
#include "Log.hpp"
#include "SdlError.hpp"
#include "Utils.hpp"

ComputePipeline::ComputePipeline(const GpuDevice& device, const std::filesystem::path& shaderPath,
                                 std::string_view entryPoint)
    : m_Device(device) {
    /* Check entry point */
    if (entryPoint.empty() || entryPoint[0] == '\0') {
        throw std::runtime_error("Requested compute shader's entrypoint is invalid");
    }

    auto code = Utils::LoadRawFile(shaderPath);

    auto* meta = SDL_ShaderCross_ReflectComputeSPIRV(reinterpret_cast<uint8_t*>(code->data()), code->size(), 0);
    if (!meta) {
        ThrowSdlError("SDL_ShaderCross_ReflectComputeSPIRV failed");
    }

    m_ThreadCountX = meta->threadcount_x;
    m_ThreadCountY = meta->threadcount_y;
    m_ThreadCountZ = meta->threadcount_z;

    SDL_ShaderCross_SPIRV_Info info{};
    info.bytecode = reinterpret_cast<uint8_t*>(code->data());
    info.bytecode_size = code->size();
    info.entrypoint = entryPoint.data();
    info.shader_stage = SDL_SHADERCROSS_SHADERSTAGE_COMPUTE;

    m_Handle = SDL_ShaderCross_CompileComputePipelineFromSPIRV(device.GetHandle(), &info, meta, 0);

    SDL_free(meta);

    if (!m_Handle) {
        ThrowSdlError("SDL_ShaderCross_CompileComputePipelineFromSPIRV failed");
    }

    LOG_INFO("Compute pipeline created for {}", shaderPath.string());
}

ComputePipeline::ComputePipeline(ComputePipeline&& other) noexcept
    : m_Device(other.m_Device),
      m_Handle(std::exchange(other.m_Handle, nullptr)),
      m_ThreadCountX(other.m_ThreadCountX),
      m_ThreadCountY(other.m_ThreadCountY),
      m_ThreadCountZ(other.m_ThreadCountZ) {}

ComputePipeline::~ComputePipeline() {
    if (m_Handle) {
        SDL_ReleaseGPUComputePipeline(m_Device.GetHandle(), m_Handle);
    }
}
