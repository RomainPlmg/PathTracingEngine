#include "Input.hpp"

bool Input::IsKeyPressed(SDL_Keycode keycode) {
    int numkeys = 0;
    const bool* state = SDL_GetKeyboardState(&numkeys);
    SDL_Scancode scancode = SDL_GetScancodeFromKey(keycode, NULL);

    return state[scancode];
}

void Input::GetMousePosition(float* x, float* y) { SDL_GetMouseState(x, y); }

bool Input::IsMouseButtonPressed(SDL_MouseButtonFlags button) {
    SDL_MouseButtonFlags flags = SDL_GetMouseState(nullptr, nullptr);
    return (flags & 1 << (button - 1)) != 0;
}

void Input::EnableCursor(bool enable) {
    if (enable) {
        SDL_ShowCursor();
    } else {
        SDL_HideCursor();
    }
}