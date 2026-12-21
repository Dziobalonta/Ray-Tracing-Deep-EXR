#pragma once

#include "scene/camera.h"
#include "core/ray.h"
#include "core/framebuffer.h"
#include "scene/scene.h"
#include "core/settings.h"

inline std::uint64_t primaryRayCount = 0;

void renderWhittedAdaptive(const Scene& scene, const Camera& camera, Framebuffer& fb, const RenderSettings& settings);

void renderDistributed(const Scene& scene, const Camera& camera, Framebuffer& fb, const RenderSettings& settings);

void render(const Scene& scene, const Camera& camera, Framebuffer& fb, const RenderSettings& settings);