#pragma once 

#include <random>
#include <cmath>

#include "core/ray.h"

inline double random01()
{
  static std::mt19937 generator(2115); // fixed seed → same image every run
  static std::uniform_real_distribution<double> dist(0.0, 1.0);
  return dist(generator);
}

// Random point inside a disk of 'radius' around 'center', facing direction 'normal'
inline point3 randomPointOnDisk(const point3& center, const vec3& normal, double radius)
{
  // Two directions u, v perpendicular to the normal (they span the disk)
  vec3 helper = (std::abs(normal.x) > 0.9) ? vec3(0, 1, 0) : vec3(1, 0, 0);
  vec3 u = normalize(cross(helper, normal));
  vec3 v = cross(normal, u);

  // Random point in the unit disk
  // DO random points in the square until one lands inside the circle
  double x, y;
  do {
    x = 2.0 * random01() - 1.0;
    y = 2.0 * random01() - 1.0;
  } while (x * x + y * y > 1.0);

  return center + radius * (x * u + y * v);
}