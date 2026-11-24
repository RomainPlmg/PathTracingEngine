#pragma once

#include <SDL3/SDL.h>

class GpuDevice;
class Frame;

class ImGuiLayer {
   public:
    ImGuiLayer(SDL_Window* window, const GpuDevice& device);
    ~ImGuiLayer();

    ImGuiLayer(const ImGuiLayer&) = delete;
    ImGuiLayer& operator=(const ImGuiLayer&) = delete;

    void HandleEvent(const SDL_Event& event);
    void BeginFrame();
    void Render(Frame& frame) const;
};