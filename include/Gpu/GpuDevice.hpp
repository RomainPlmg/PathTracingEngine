#pragma once

#include <SDL3/SDL_gpu.h>

class Window;
class Frame;

class GpuDevice {
   public:
    explicit GpuDevice(Window& window);
    ~GpuDevice();

    GpuDevice(const GpuDevice&) = delete;
    GpuDevice& operator=(const GpuDevice&) = delete;

    // Acquires a command buffer + swapchain texture for this frame.
    [[nodiscard]] Frame BeginFrame();

    [[nodiscard]] SDL_GPUDevice* GetHandle() const { return m_Handle; }
    [[nodiscard]] SDL_GPUTextureFormat GetSwapchainFormat() const;

    void WaitIdle() const;

   private:
    SDL_GPUDevice* m_Handle = nullptr;
    Window& m_Window;
};
