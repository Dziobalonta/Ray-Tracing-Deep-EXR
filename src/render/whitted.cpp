#include "whitted.h"

#include "core/vec3.h"
#include "core/ray.h"
#include "core/constants.h"
#include "scene/scene.h"

#include <algorithm> // max

static color background() {
  return color(0.0, 0.0, 0.0);
}

// Whitted (1980) illumination:
// I = I_a + k_d*Σ_j(N*L_j) + k_s*S + k_t*T
color trace(const Ray& ray, const Scene &scene)
{
  Hit hit;

  if (!scene.intersect(ray, tMinEpsilon, Infinity, hit))
  {
    return background();
  }

  const Material& m = *hit.material;
  vec3 N = hit.normal;

  color result = m.Ia;

  for (const Light& light: scene.getLights())
  {
    // L_j: direction from the surface to light j
    vec3 L = normalize(light.position - hit.point);

    // N*L_j
    double NdotL = std::max(0.0, dot(N, L)); //  light behind the surface contributes 0

    result += m.kd * light.intensity * NdotL;
  }
  
  return result;
}