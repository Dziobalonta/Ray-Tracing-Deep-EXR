#include <iostream>
#include <SDL3/SDL.h>

int main() {
  bool running = true;

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
    SDL_Quit();
    return 1;
  }

  SDL_Window *win = SDL_CreateWindow("Hello World!", 640, 480, 0);
  if (win == nullptr) {
    std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
    SDL_Quit();
    return 1;
  }

  // Renderer - the object that draws into the window 
  SDL_Renderer *ren = SDL_CreateRenderer(win, nullptr); //  nullptr - let SDL pick the best driver
  if (ren == nullptr) {
    std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 1;
  }

  while(running) {
    // Handle all events that happened since the last frame
    SDL_Event event;
    while (SDL_PollEvent(&event)) {

      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }

      SDL_SetRenderDrawColor(ren, 30, 30, 60, 255);
      SDL_RenderClear(ren); // clear the window
      SDL_RenderPresent(ren); // show pixels on screen

    }
  }

  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();  
  return 0;
}