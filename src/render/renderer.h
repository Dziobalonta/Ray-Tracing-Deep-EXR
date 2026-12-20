#pragma once

#include "scene/camera.h"
#include "core/ray.h"
#include "core/framebuffer.h"
#include "scene/scene.h"

inline std::uint64_t primaryRayCount = 0;

void render(const Scene& scene, const Camera& camera, Framebuffer& fb);