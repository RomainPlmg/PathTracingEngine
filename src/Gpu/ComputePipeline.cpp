#include "ComputePipeline.hpp"

#include <stdexcept>
#include <utility>

#include "GpuDevice.hpp"
#include "Log.hpp"

ComputePipeline::ComputePipeline(const GpuDevice& device, const std::filesystem::path& shaderPath,
                                 ComputeShaderInfo shaderInfo)
    : m_Device(device),
      m_ThreadCountX(shaderInfo.threadcountX),
      m_ThreadCountY(shaderInfo.threadcountY),
      m_ThreadCountZ(shaderInfo.threadcountZ) {
    SDL_GPUComputePipelineCreateInfo sdlInfo{};
    sdlInfo.format = SDL_GPU_SHADERFORMAT_DXIL;
    sdlInfo.num_readonly_storage_buffers = shaderInfo.roStorageBuffers;
    sdlInfo.num_readonly_storage_textures = shaderInfo.roStorageTextures;
    sdlInfo.num_readwrite_storage_buffers = shaderInfo.storageBuffers;
    sdlInfo.num_readwrite_storage_textures = shaderInfo.storageTextures;
    sdlInfo.num_uniform_buffers = shaderInfo.uniformBuffers;
    sdlInfo.num_samplers = shaderInfo.samplers;

    /* Check entry point */
    if (!shaderInfo.entryPoint || shaderInfo.entryPoint[0] == '\0') {
        throw std::runtime_error("Requested compute shader's entrypoint is invalid");
    }
    sdlInfo.entrypoint = shaderInfo.entryPoint;

    /* Check thread groups */
    if (!shaderInfo.threadcountX || !shaderInfo.threadcountY || !shaderInfo.threadcountZ) {
        throw std::runtime_error("Requested thread group is invalid");
    }

    sdlInfo.threadcount_x = shaderInfo.threadcountX;
    sdlInfo.threadcount_y = shaderInfo.threadcountY;
    sdlInfo.threadcount_z = shaderInfo.threadcountZ;

    /* Check the format of the byte code */
    const auto requested = static_cast<Uint32>(sdlInfo.format);
    const auto supported = static_cast<Uint32>(SDL_GetGPUShaderFormats(device.GetHandle()));

    if (requested == 0 || (requested & (requested - 1)) != 0 || (supported & requested) == 0) {
        throw std::runtime_error("Requested compute shader format is invalid with the  GPU device capabilities");
    }

    size_t codeSize = 0;
    auto* code = SDL_LoadFile(shaderPath.string().c_str(), &codeSize);

    if (!code) {
        LOG_ERROR("{}", SDL_GetError());
        throw std::runtime_error("Fail to load file.");
    }

    sdlInfo.code = static_cast<const uint8_t*>(code);
    sdlInfo.code_size = codeSize;

    m_Handle = SDL_CreateGPUComputePipeline(device.GetHandle(), &sdlInfo);
    SDL_free(code);

    if (!m_Handle) {
        LOG_ERROR("{}", SDL_GetError());
        throw std::runtime_error("Fail to create compute pipeline object.");
    }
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
