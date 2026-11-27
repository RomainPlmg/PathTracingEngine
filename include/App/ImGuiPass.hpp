#pragma once

#include <concepts>
#include <memory>
#include <string>
#include <vector>

#include "ImGuiLayer.hpp"
#include "Panel.hpp"

class Window;
class GpuDevice;

class ImGuiPass {
   public:
    ImGuiPass(const Window& window, const GpuDevice& device);

    template <std::derived_from<Panel> T, typename... Args>
    T& AddPanel(Args&&... args) {
        auto panel = std::make_unique<T>(std::forward<Args>(args)...);
        T& ref = *panel;
        m_Panels.push_back(std::move(panel));
        return ref;
    }

    void HandleEvent(const SDL_Event& event);
    void Draw();

    [[nodiscard]] const ImGuiLayer* GetHandle() const { return &m_Handle; }

   private:
    ImGuiLayer m_Handle;
    std::vector<std::unique_ptr<Panel>> m_Panels;

    std::string m_APIName;
    std::string m_GPUName;
};