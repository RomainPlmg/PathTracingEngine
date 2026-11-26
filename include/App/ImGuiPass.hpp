#pragma once

#include "ImGuiLayer.hpp"
#include "Data.hpp"

class Window;
class GpuDevice;

class ImGuiPass {
   public:
    ImGuiPass(const Window& window, const GpuDevice& device);

    void BeginFrame();
    void HandleEvent(const SDL_Event& event);
    void DrawSettingPanel();

    [[nodiscard]] const ImGuiLayer* GetHandle() const { return &m_Handle; }

   private:
    ImGuiLayer m_Handle;

    std::string m_APIName;
    std::string m_GPUName;
};