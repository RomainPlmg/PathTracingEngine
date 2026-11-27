#pragma once

#include <SDL3/SDL.h>

#include <concepts>
#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "RenderPass.hpp"
#include "UploadQueue.hpp"

class GpuDevice;
class Frame;
class Texture2D;
class ImGuiLayer;

class Renderer {
   public:
    struct Stats {
        std::string apiName;
        std::string gpuName;
        uint32_t width = 0, height = 0;
        float dt = 1.0f;
        uint32_t fps = 0;
    };

    explicit Renderer(const GpuDevice& device);

    template <std::derived_from<RenderPass> T, typename... Args>
    T& AddPass(Args&&... args) {
        auto pass = std::make_unique<T>(std::forward<Args>(args)...);
        T& ref = *pass;
        m_Passes.push_back(std::move(pass));
        return ref;
    }

    void SetOutput(const Texture2D* texture) { m_Output = texture; }
    void SetImGuiLayer(const ImGuiLayer* imgui) { m_ImGui = imgui; }

    void RenderFrame(Frame& frame, const FrameData& data);
    void HandleEvent(const SDL_Event& event);

    [[nodiscard]] const GpuDevice& GetDevice() const { return m_Device; }
    [[nodiscard]] const Stats& GetStats() const { return m_Stats; }

   private:
    const GpuDevice& m_Device;
    Stats m_Stats;
    std::vector<std::unique_ptr<RenderPass>> m_Passes;
    UploadQueue m_Uploads;
    const Texture2D* m_Output = nullptr;
    const ImGuiLayer* m_ImGui = nullptr;
    float m_Time = 0.0f;
};
