#pragma once

#include "core/framebuffer.h"

#include <string>

// Save to the PNG. Returns false if writing failed
bool savePNG(const Framebuffer& fb, const std::string& path);