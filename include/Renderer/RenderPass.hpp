#pragma once

class Frame;
struct RenderView;

class RenderPass {
   public:
    virtual ~RenderPass() = default;

    virtual void Execute(Frame& frame, const RenderView& view) = 0;
};
