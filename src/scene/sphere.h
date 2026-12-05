#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include "scene/hit.h"

class Sphere
{
private:
  point3 center;
  double radius;
public:
  Sphere(const point3& _center, double _radius): center(_center), radius(_radius) {}
  ~Sphere();


  // Does the ray hit this sphere with tMin < t < tMax?
  // If yes: fills 'hit' and returns true. If no: returns false and leaves 'hit' unchanged.
  bool intersect(const ray& r, double tMin, double tMax, hit& hit) const;
};