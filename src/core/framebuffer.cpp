#include "core/framebuffer.h"

#include <algorithm> // std::clamp, std::fill

Framebuffer::Framebuffer(int width, int height)
    : w(width), h(height), pixels(width * height) // vector of w * h black pixels
{}

void Framebuffer::clear(const color& c) {
    std::fill(pixels.begin(), pixels.end(), c); // set every pixel to c
}

// One channel: 0.0-1.0 double  ->  0-255 byte
static std::uint8_t toByte(double v) {
    v = std::clamp(v, 0.0, 1.0); // values above 1 (too bright) become 1

    // v * 255.0 scales 0–1 up to 0–255
    return static_cast<std::uint8_t>(v * 255.0 + 0.5); // +0.5 rounds instead of cutting off
}

std::vector<std::uint8_t> Framebuffer::toRGBA8() const {

    // 4 times as long as the pixel list, because each pixel needs 4 bytes (R, G, B, A)
    std::vector<std::uint8_t> bytes(pixels.size() * 4);

    for (std::size_t i = 0; i < pixels.size(); i++) {
        bytes[i * 4 + 0] = toByte(pixels[i].x); // R
        bytes[i * 4 + 1] = toByte(pixels[i].y); // G
        bytes[i * 4 + 2] = toByte(pixels[i].z); // B
        bytes[i * 4 + 3] = 255; // A: fully opaque
    }
    return bytes;
}