#pragma once

#include <SDL3/SDL.h>

#include <format>
#include <stdexcept>
#include <string_view>

// Throws a std::runtime_error with `what` followed by SDL's last error message.
[[noreturn]] inline void ThrowSdlError(std::string_view what) {
    throw std::runtime_error(std::format("{}: {}", what, SDL_GetError()));
}
