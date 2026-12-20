#pragma once

#include "scene/camera.h"
#include "core/ray.h"
#include "core/framebuffer.h"
#include "scene/scene.h"

inline std::uint64_t primaryRayCount = 0;

void renderWhittedAdaptive(const Scene& scene, const Camera& camera, Framebuffer& fb);

void renderDistributed(const Scene& scene, const Camera& camera, Framebuffer& fb, int n);