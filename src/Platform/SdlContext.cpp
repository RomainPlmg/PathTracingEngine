#include "SdlContext.hpp"

#include "Log.hpp"
#include "SdlError.hpp"

SdlContext::SdlContext(SDL_InitFlags flags) {
    if (!SDL_Init(flags)) {
        ThrowSdlError("SDL_Init failed");
    }
    LOG_DEBUG("SDL initialized");
}

SdlContext::~SdlContext() {
    SDL_Quit();
    LOG_DEBUG("SDL shut down");
}
