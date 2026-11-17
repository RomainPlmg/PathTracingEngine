#pragma once

#include <SDL3/SDL_gpu.h>

class Texture2D;

class Frame {
   public:
    Frame(SDL_GPUCommandBuffer* cmd, SDL_GPUTexture* swapchain, Uint32 width, Uint32 height);
    ~Frame();

    Frame(const Frame&) = delete;
    Frame& operator=(const Frame&) = delete;
    Frame(Frame&& other) noexcept;
    Frame& operator=(Frame&&) = delete;

    void BlitOn(const Texture2D& texture);

    // False when the window is minimized: record nothing that targets the swapchain.
    [[nodiscard]] bool HasSwapchain() const { return m_Swapchain != nullptr; }

    [[nodiscard]] SDL_GPUCommandBuffer* GetCommandBuffer() const { return m_CommandBuffer; }
    [[nodiscard]] SDL_GPUTexture* GetSwapchainTexture() const { return m_Swapchain; }
    [[nodiscard]] Uint32 GetWidth() const { return m_Width; }
    [[nodiscard]] Uint32 GetHeight() const { return m_Height; }

   private:
    SDL_GPUCommandBuffer* m_CommandBuffer = nullptr;
    SDL_GPUTexture* m_Swapchain = nullptr;
    Uint32 m_Width = 0;
    Uint32 m_Height = 0;
};
