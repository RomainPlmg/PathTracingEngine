#include "Frame.hpp"

#include <utility>

#include "Log.hpp"
#include "Texture2D.hpp"

Frame::Frame(SDL_GPUCommandBuffer* cmd, SDL_GPUTexture* swapchain, Uint32 width, Uint32 height)
    : m_CommandBuffer(cmd), m_Swapchain(swapchain), m_Width(width), m_Height(height) {}

Frame::Frame(Frame&& other) noexcept
    : m_CommandBuffer(std::exchange(other.m_CommandBuffer, nullptr)),
      m_Swapchain(std::exchange(other.m_Swapchain, nullptr)),
      m_Width(other.m_Width),
      m_Height(other.m_Height) {}

Frame::~Frame() {
    if (m_CommandBuffer && !SDL_SubmitGPUCommandBuffer(m_CommandBuffer)) {
        LOG_ERROR("SDL_SubmitGPUCommandBuffer failed: {}", SDL_GetError());
    }
}

void Frame::BlitOn(const Texture2D& texture) {
    SDL_GPUBlitInfo blit{};

    blit.source.texture = texture.GetHandle();
    blit.source.w = texture.GetWidth();
    blit.source.h = texture.GetHeight();

    blit.destination.texture = m_Swapchain;
    blit.destination.w = m_Width;
    blit.destination.h = m_Height;

    blit.load_op = SDL_GPU_LOADOP_DONT_CARE;
    blit.filter = SDL_GPU_FILTER_LINEAR;

    SDL_BlitGPUTexture(m_CommandBuffer, &blit);
}
