#pragma once

#include <SDL3/SDL.h>

#include <string>

// Owns the OS window only. Knows nothing about the GPU.
class Window {
   public:
    Window(const std::string& title, int width, int height);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    // Updates internal state from window events (resize, close...).
    void HandleEvent(const SDL_Event& event);

    [[nodiscard]] SDL_Window* GetHandle() const { return m_Handle; }
    [[nodiscard]] bool ShouldClose() const { return m_ShouldClose; }
    [[nodiscard]] int GetWidth() const { return m_Width; }    // in pixels
    [[nodiscard]] int GetHeight() const { return m_Height; }  // in pixels

   private:
    SDL_Window* m_Handle = nullptr;
    int m_Width = 0;
    int m_Height = 0;
    bool m_ShouldClose = false;
};
