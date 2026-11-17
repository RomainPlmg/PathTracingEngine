#pragma once

#include <SDL3/SDL.h>

// RAII guard for SDL_Init / SDL_Quit. Must outlive every other SDL object.
class SdlContext {
   public:
    explicit SdlContext(SDL_InitFlags flags);
    ~SdlContext();

    SdlContext(const SdlContext&) = delete;
    SdlContext& operator=(const SdlContext&) = delete;
};
