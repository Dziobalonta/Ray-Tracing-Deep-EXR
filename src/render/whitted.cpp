#include "whitted.h"

#include "core/vec3.h"
#include "core/ray.h"
#include "core/constants.h"
#include "scene/scene.h"

#include <algorithm> // max
#include <cmath> // abs, sqrt

static color background() {
  return color(0.0, 0.0, 0.0);
}

// Whitted (1980) illumination:
// I = I_a + k_d*Σ_j(N*L_j) + k_s*S + k_t*T
color trace(const Ray& ray, const Scene &scene, int depth)
{
  // Too many bounces: stop and contribute nothing
  if (depth <= 0) {
    return color(0.0, 0.0, 0.0);
  }

  Hit hit;

  if (!scene.intersect(ray, tMinEpsilon, Infinity, hit))
  {
    return background();
  }

  const Material& m = *hit.material;
  vec3 N = hit.normal;
  vec3 V = ray.direction;
  double kn = m.kn;         // index of refraction ratio: after / before

  // N must face the incoming ray (V*N < 0). If not, we are inside
  if (dot(V, N) > 0.0) {
    N = -N;
    kn = 1.0 / m.kn;
  }


  // BASE COLOR 
  // I_a + k_d*Σ_j(N*L_j)
  color result = m.Ia;

  for (const Light& light: scene.getLights())
  {
    // L_j: direction from the surface to light j
    vec3 L = normalize(light.position - hit.point);

    // N*L_j
    double NdotL = std::max(0.0, dot(N, L)); //  light behind the surface contributes 0

    result += m.kd * light.intensity * NdotL;
  }

  // REFRACTION
  // k_t * T
  // T - the intensity of light from the P direction

  if(m.kt > 0.0) {

    // V_p = V / |V*N|
    // k_f = 1 / sqrt( (k_n)^2 * |V_p|^2 − |V_p + N|^2 )
    // P = k_f (N + V_p) − N
    vec3 Vp = V / std::abs(dot(V,N)); // V'
    // vec3 R = Vp + 2 * N;              // R
    vec3 VpulsN = Vp + N;

    double underRoot = kn * kn * dot(Vp, Vp) - dot(VpulsN, VpulsN); // (k_n)^2 * |V_p|^2 − |V_p + N|^2
    
    if (underRoot > 0.0) { // failsafe
      double kf = 1 / std::sqrt(underRoot); // k_f = 1 / sqrt(...)
      vec3 P = kf * VpulsN - N; // P

      // !!! Recursion
      color T = trace(Ray(hit.point, normalize(P)), scene, depth - 1);
      
      result += m.kt * T;
    }
  }

  return result;
}