#pragma once

struct SDL_Window;
struct SDL_Renderer;

class Window {
public:
    Window(const char* title, int width, int height); // creates SDL window + renderer
    ~Window(); // destroys them

    // A Window owns SDL resources, so copying it would mean two objects destroying the same window. Copying Forbidden
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    void pollEvents(); // handle all pending events
    void present(); // draw the current frame and show it
    bool isOpen() const { return running; } // false after the user closed the window

private:
    SDL_Window* win = nullptr;
    SDL_Renderer* ren = nullptr;
    bool running = true;
};
