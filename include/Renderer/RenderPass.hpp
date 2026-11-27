#pragma once

#include <cstdint>

class UploadQueue;
class Frame;
class FrameData;

class RenderPass {
   public:
    virtual ~RenderPass() = default;

    virtual void Prepare(UploadQueue& /*unused*/, const FrameData& /*unused*/) {}
    virtual void Execute(Frame& frame, const FrameData& data) = 0;
    virtual void OnResize(uint32_t width, uint32_t height) = 0;
};
