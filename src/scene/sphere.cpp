#include "sphere.h"

#include <cmath> // sqrt

// The intersection of the ray and the sphere is determined as:
// P = S + t*V
// t < 0: no solution, so the ray misses the sphere.
// t = 0: the ray just touches its edge.
// t > 0: two solutions. The ray enters.
// Intersection condition:
// S*V < 0
bool Sphere::intersect(const Ray &r, double tMin, double tMax, Hit &hit) const
{
  //   S = ray origin relative to the spheres centre (sphere moved to the origin)
  //   V = ray direction
  //   t  = ( -S*V +/- sqrt( |V|^2 r^2 - |S x V|^2 ) ) / |V|^2
  vec3 S = r.origin - center;
  vec3 V = r.direction;

  double VV = dot(V,V);
  double SV = dot(S,V);
  vec3 SxV = cross(S,V);

  double InSqrt = VV * radius * radius - dot(SxV, SxV);
  if (InSqrt < 0.0) { 
    // No way for t to be positive so ray must have missed
    return false;
  }

  double sqrtD = std::sqrt(InSqrt);

  // Two possible hits
  // t_- = (−SV − sqrtD) / VV
  // t_+ = (−SV + sqrtD) / VV
  double t = (-SV - sqrtD) / VV; // Nearer one

  if (t >= tMax || t <= tMin) {   // not in the window
    t = (-SV + sqrtD) / VV;       // then the farther one (exit)
    if (t <= tMin || t >= tMax) { // not in the window either?
        return false;             // no valid hit
    }
  }
  
  hit.t = t;
  hit.point = r.at(t); // convert to world space
  // normal = (point - C) / r
  hit.normal = (hit.point - center) / radius;
  hit.material = &material;
  return true;
}

Sphere::~Sphere()
{
}
