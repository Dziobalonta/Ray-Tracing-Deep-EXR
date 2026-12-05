#pragma once

#include "core/ray.h"
#include "scene/hit.h"

class Shape
{
public:
  explicit Shape(const Material& _material) : material(_material) {}
  virtual ~Shape() = default;

  // Does the ray hit this sphere with tMin < t < tMax?
  // If yes: fills 'hit' and returns true. If no: returns false and leaves 'hit' unchanged.
  virtual bool intersect(const Ray& r, double tMin, double tMax, Hit& hit) const = 0;

protected:
  Material material; // Sphere/Plane can access it, outside cant
};

