#include "SdlContext.hpp"

#include <SDL3_shadercross/SDL_shadercross.h>

#include "Log.hpp"
#include "SdlError.hpp"

SdlContext::SdlContext(SDL_InitFlags flags) {
    if (!SDL_Init(flags)) {
        ThrowSdlError("SDL_Init failed");
    }

    if (!SDL_ShaderCross_Init()) {
        ThrowSdlError("SDL_ShaderCross_Init failed");
    }

    LOG_DEBUG("SDL initialized");
}

SdlContext::~SdlContext() {
    SDL_Quit();
    SDL_ShaderCross_Quit();
    LOG_DEBUG("SDL shut down");
}
