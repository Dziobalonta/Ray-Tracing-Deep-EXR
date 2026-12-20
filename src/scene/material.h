#pragma once

#include "core/vec3.h"

// Surface properties - Whitteds illumination model:
// I = I_a + k_d*Σ(N*L_j) + k_s*S + k_t*T
struct Material
{
  color  Ia = color(0.1, 0.1, 0.1);   // ambient - how much ambient light the surface reflects
  color  kd = color(0.8, 0.8, 0.8);   // diffuse - the surfaces matte color
  double ks = 0.0;                    // specular - mirror reflection strength
  double kt = 0.0;                    // transmission - transparency
  double kn = 1.0;                    // index of refraction (air 1.0, water 1.33, glass ~1.5)
  double n  = 50.0;                   // Phong exponent - glossiness (higher = smaller, sharper highlight)
};