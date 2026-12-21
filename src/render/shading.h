#pragma once

#include "cstdint"

#include "core/ray.h"
#include "core/vec3.h"
#include "scene/scene.h"
#include "core/constants.h"
#include "core/settings.h"

// Ray statistics
inline std::uint64_t traceRayCount  = 0; // rays traced by trace(): primary + reflected + refracted
inline std::uint64_t shadowRayCount = 0; // shadow rays toward lights

// Whitted (1980) illumination:
// I = I_a + k_d*Σ_j(N*L_j) + k_s*S + k_t*T

// depth = how many more levels the ray tree may grow (start with settings.maxDepth)
color trace(const Ray& ray, const Scene& scene, const RenderSettings& settings, int depth);
