#include "core/image_io.h"

// Put stb's function code into THIS .cpp file
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

bool savePNG(const Framebuffer& fb, const std::string& path) {
    std::vector<std::uint8_t> bytes = fb.toRGBA8();   // doubles -> 0-255 bytes

    int ok = stbi_write_png(
        path.c_str(),      // file name (stb is a C library, so it wants a C string)
        fb.width(),
        fb.height(),
        4, // channels per pixel: R, G, B, A
        bytes.data(), // pointer to the first byte
        fb.width() * 4 // bytes per row
    );

    return ok != 0; // stb returns 0 on failure
}