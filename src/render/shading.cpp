#include "shading.h"

#include "core/vec3.h"
#include "core/ray.h"
#include "core/constants.h"
#include "scene/scene.h"
#include "core/random.h"

#include <algorithm> // max
#include <cmath> // abs, sqrt

// Colour for a ray that hits nothing: blue when pointing up, light blue when pointing down
static color background(const Ray& r) {
  // direction.y is between -1 (straight down) and +1 (straight up)
  // Turning that into a = 0 (down) .. 1 (up)
  double a = 0.5 * (r.direction.y + 1.0);

  color lightBlue(0.2, 0.5, 0.7);
  color blue(0.5, 0.7, 1.0);

  // interpolation
  return a * blue + (1.0 - a) * lightBlue;
}

// Whitted (1980) illumination:
// I = I_a + k_d*Σ_j(N*L_j) + k_s*S + k_t*T
color trace(const Ray& ray, const Scene &scene, const RenderSettings& settings, int depth)
{

  // Too many bounces: stop and contribute nothing
  if (depth <= 0) {
    return color(0,0,0);
  }

  traceRayCount++;
  Hit hit;

  if (!scene.intersect(ray, tMinEpsilon, Infinity, hit))
  {
    return background(ray);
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
    point3 lightPoint = light.position;

    // Cook 1984: "choose a location on the light and trace a ray from the visible point to that location"
    // The light seen from the surface looks like a disk facing the surface point
    if (settings.method == Method::Cook)
    {
      vec3 facing = normalize(hit.point - light.position);
      lightPoint = randomPointOnDisk(light.position, facing, light.size);
    }
    
    // Computing normalize(light.position - hit.point) manually to use the variables later
    vec3 toLight = lightPoint - hit.point;
    double distanceToLight = toLight.length();
    // L_j: direction from the surface to light j
    vec3 L = toLight / distanceToLight;

    Ray shadowRay(hit.point, L);
    Hit blocker;

    double lightPassing = 1.0;

    shadowRayCount++;
    if (scene.intersect(shadowRay, tMinEpsilon, distanceToLight, blocker))
    {
      // in shadow: this light is opaque blocker (kt = 0) -> 0, glass (kt = 0.85) -> 0.85
      lightPassing = blocker.material->kt;
    }
    

    // N*L_j
    double NdotL = std::max(0.0, dot(N, L)); //  light behind the surface contributes 0

    // Phong highlight: k_s * (N*L'_j)^n
    if (NdotL > 0.0)
    {
      // the direction exactly in the middle between two directions - the bisector of an angle
      vec3 Lhalf = normalize(L - V); // L'_j: halfway between the cam (-V) and the light
      double NdotLhalf = std::max(0.0, dot(N,Lhalf));

      result += m.ks * light.intensity * std::pow(NdotLhalf, m.n) * lightPassing;
    }

    result += m.kd * light.intensity * NdotL * lightPassing;
  }


  // REFLECTION
  // k_s * S
  // S - the intensity of light incident from the S direction
  // Vp = V / |V*N|
  //  R = Vp + 2 * N
  vec3 Vp = V / std::abs(dot(V,N)); // Vp

  if (m.ks > 0.0)
  {
    vec3 R = Vp + 2 * N; // R

    // !!! Recursion
    color S = trace(Ray(hit.point, normalize(R)), scene, settings, depth - 1);
    
    result += m.ks * S;
  }
  

  // REFRACTION
  // k_t * T
  // T - the intensity of light from the P directionsettings


  // k_f = 1 / sqrt( (k_n)^2 * |V_p|^2 − |V_p + N|^2 )
  // P = k_f (N + V_p) − N


  if(m.kt > 0.0) {
    vec3 VpulsN = Vp + N;

    double underRoot = kn * kn * dot(Vp, Vp) - dot(VpulsN, VpulsN); // (k_n)^2 * |V_p|^2 − |V_p + N|^2
    
    if (underRoot > 0.0) { // failsafe
      double kf = 1 / std::sqrt(underRoot); // k_f = 1 / sqrt(...)
      vec3 P = kf * VpulsN - N; // P

      // !!! Recursion
      color T = trace(Ray(hit.point, normalize(P)), scene, settings, depth - 1);
      
      result += m.kt * T;
    }  else if (settings.keepLightOnTotalInternalReflection){
      // This is an Extension to Whitted method
      // T is assumed to be zero because of total internal reflection
      // Extension: send the k_t share along R instead of losing it
      vec3 R = Vp + 2.0 * N; // R
      color S = trace(Ray(hit.point, normalize(R)), scene, settings, depth - 1);
      result += m.kt * S;
    }
  }

  return result;
}