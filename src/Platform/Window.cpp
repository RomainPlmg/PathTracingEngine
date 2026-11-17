#include "Window.hpp"

#include "Log.hpp"
#include "SdlError.hpp"

Window::Window(const std::string& title, int width, int height)
    : m_Handle(SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY)) {
    if (!m_Handle) {
        ThrowSdlError("SDL_CreateWindow failed");
    }
    SDL_GetWindowSizeInPixels(m_Handle, &m_Width, &m_Height);
    LOG_INFO("Window created ({}x{} px)", m_Width, m_Height);
}

Window::~Window() {
    SDL_DestroyWindow(m_Handle);
    LOG_DEBUG("Window destroyed");
}

void Window::HandleEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_EVENT_QUIT:
            m_ShouldClose = true;
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            if (event.window.windowID == SDL_GetWindowID(m_Handle)) {
                m_ShouldClose = true;
            }
            break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            m_Width = event.window.data1;
            m_Height = event.window.data2;
            LOG_DEBUG("Window resized ({}x{} px)", m_Width, m_Height);
            break;
        default:
            break;
    }
}
