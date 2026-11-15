#include "app/window.h"

#include <SDL3/SDL.h>
#include <stdexcept> // std::runtime_error
#include <string>

Window::Window(const char* title, int width, int height) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(std::string("SDL_Init failed: ") + SDL_GetError());
    }

    win = SDL_CreateWindow(title, width, height, 0);
    if (win == nullptr) {
        std::string err = SDL_GetError();
        SDL_Quit();
        throw std::runtime_error("SDL_CreateWindow failed: " + err);
    }

    // Renderer - the object that draws into the window 
    ren = SDL_CreateRenderer(win, nullptr);
    if (ren == nullptr) {
        std::string err = SDL_GetError();
        SDL_DestroyWindow(win);
        SDL_Quit();
        throw std::runtime_error("SDL_CreateRenderer failed: " + err);
    }

    // VSync: SDL_RenderPresent waits for the monitor's refresh
    SDL_SetRenderVSync(ren, 1);
}

Window::~Window() {
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
}

void Window::pollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

        if (event.type == SDL_EVENT_QUIT) {
            running = false;
        }

    }
}

void Window::present() {
    SDL_SetRenderDrawColor(ren, 30, 30, 60, 255);
    SDL_RenderClear(ren);
    SDL_RenderPresent(ren);
}
