#pragma once

#include "core/vec3.h"

#include <cstdint>
#include <vector>

class Framebuffer {
public:
    Framebuffer(int width, int height);

    int width()  const { return w; }
    int height() const { return h; }

    void setPixel(int x, int y, const color& c) { pixels[index(x, y)] = c; }
    const color& getPixel(int x, int y) const   { return pixels[index(x, y)]; }

    void clear(const color& c = color(0, 0, 0)); // default: black

    // Convert to 4 bytes per pixel (R, G, B, A), 0-255, for the screen or image files
    std::vector<std::uint8_t> toRGBA8() const;

private:
    int index(int x, int y) const { return y * w + x; } // (x, y) -> position in the vector

    int w = 0;
    int h = 0;
    std::vector<color> pixels; // w * h colors, row by row
};