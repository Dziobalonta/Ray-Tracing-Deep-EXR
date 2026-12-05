#pragma once

#include "core/vec3.h"
#include "core/ray.h"
#include "scene/hit.h"
#include "scene/shape.h"

// Infinite flat surface through 'point', facing 'normal'.
// A point X lies on the plane when dot(X - point, normal) == 0.
class Plane: public Shape
{
private:
  point3 point; // where the plane is. Any point on it works
  vec3 normal; // how its tilted
public:
  Plane(const point3& _point, const vec3& _normal, const Material& _material)
  : Shape(_material), point(_point), normal(normalize(_normal)) {}
  ~Plane();

  bool intersect(const Ray& r, double tMin, double tMax, Hit& hit) const override;
};