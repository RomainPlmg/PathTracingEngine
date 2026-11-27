#pragma once

class Panel {
   public:
    virtual ~Panel() = default;
    virtual bool Draw() = 0;
};