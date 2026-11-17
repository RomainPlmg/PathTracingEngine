#pragma once

#include <SDL3/SDL.h>

class Input {
   public:
    static bool IsKeyPressed(SDL_Keycode keycode);
    static void GetMousePosition(float* x, float* y);
    static bool IsMouseButtonPressed(SDL_MouseButtonFlags button);
    static void EnableCursor(bool enable);
};