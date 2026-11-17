#pragma once

#include <concepts>
#include <memory>
#include <utility>
#include <vector>

#include "RenderPass.hpp"

class GpuDevice;
class Frame;
class Texture2D;

class Renderer {
   public:
    explicit Renderer(const GpuDevice& device);

    template <std::derived_from<RenderPass> T, typename... Args>
    T& AddPass(Args&&... args) {
        auto pass = std::make_unique<T>(std::forward<Args>(args)...);
        T& ref = *pass;
        m_Passes.push_back(std::move(pass));
        return ref;
    }

    void SetOutput(const Texture2D* texture) { m_Output = texture; }

    void RenderFrame(Frame& frame, const RenderView& view);

    [[nodiscard]] const GpuDevice& GetDevice() const { return m_Device; }

   private:
    const GpuDevice& m_Device;
    std::vector<std::unique_ptr<RenderPass>> m_Passes;
    const Texture2D* m_Output = nullptr;
};
