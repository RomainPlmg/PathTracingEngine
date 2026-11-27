#include "GpuDevice.hpp"

#include <SDL3_shadercross/SDL_shadercross.h>

#include "Frame.hpp"
#include "Log.hpp"
#include "SDL3/SDL_gpu.h"
#include "SdlError.hpp"
#include "Window.hpp"

GpuDevice::GpuDevice(Window& window) : m_Window(window) {
#ifndef NDEBUG
    constexpr bool debugMode = true;
#else
    constexpr bool debugMode = false;
#endif

    m_Handle = SDL_CreateGPUDevice(SDL_ShaderCross_GetSPIRVShaderFormats(), debugMode, nullptr);
    if (!m_Handle) {
        ThrowSdlError("SDL_CreateGPUDevice failed");
    }

    if (!SDL_ClaimWindowForGPUDevice(m_Handle, m_Window.GetHandle())) {
        SDL_DestroyGPUDevice(m_Handle);
        ThrowSdlError("SDL_ClaimWindowForGPUDevice failed");
    }

    LOG_INFO("GPU device created (driver: {}, debug: {})", SDL_GetGPUDeviceDriver(m_Handle), debugMode);
}

GpuDevice::~GpuDevice() {
    SDL_WaitForGPUIdle(m_Handle);
    SDL_ReleaseWindowFromGPUDevice(m_Handle, m_Window.GetHandle());
    SDL_DestroyGPUDevice(m_Handle);
    LOG_DEBUG("GPU device destroyed");
}

Frame GpuDevice::BeginFrame() {
    SDL_GPUCommandBuffer* cmd = SDL_AcquireGPUCommandBuffer(m_Handle);
    if (!cmd) {
        ThrowSdlError("SDL_AcquireGPUCommandBuffer failed");
    }

    SDL_GPUTexture* swapchain = nullptr;
    Uint32 width = 0;
    Uint32 height = 0;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(cmd, m_Window.GetHandle(), &swapchain, &width, &height)) {
        SDL_CancelGPUCommandBuffer(cmd);
        ThrowSdlError("SDL_WaitAndAcquireGPUSwapchainTexture failed");
    }

    return Frame(cmd, swapchain, width, height);
}

SDL_GPUTextureFormat GpuDevice::GetSwapchainFormat() const {
    return SDL_GetGPUSwapchainTextureFormat(m_Handle, m_Window.GetHandle());
}

void GpuDevice::WaitIdle() const { SDL_WaitForGPUIdle(m_Handle); }
