#pragma once

class Frame;
class FrameData;

class RenderPass {
   public:
    virtual ~RenderPass() = default;

    virtual void Execute(Frame& frame, const FrameData& data) = 0;
};
