#pragma once

#include "core/ray.h"
#include "core/vec3.h"
#include "scene/scene.h"
#include "core/constants.h"


// Whitted (1980) illumination:
// I = I_a + k_d*Σ_j(N*L_j) + k_s*S + k_t*T

color trace(const Ray& ray, const Scene& scene, int depth = MaxDepth);