#include "plane.h"

#include "core/constants.h"

#include <cmath>

// Ray-plane intersection: "distance divided by speed"
//   distance = dot(point - origin, normal)   how far the plane is from the rays start, along the normal
//   steps = dot(direction, normal)           how much each step of the ray moves along the normal
//   t = distance / steps                     number of steps until the ray reaches the plane
bool Plane::intersect(const Ray &r, double tMin, double tMax, Hit &hit) const
{
  double steps = dot(r.direction, normal);

    // Ray parallel to the plane: it never gets closer (and we must not divide by ~0)
    if (std::abs(steps) < ParallelEpsilon) {
        return false;
    }

    double distance = dot(point - r.origin, normal);
    double t = distance / steps;

    // Negative t = plane is behind the ray
    if (t <= tMin || t >= tMax) {
        return false;
    }

    hit.t = t;
    hit.point = r.at(t);
    hit.normal = normal;    // a plane faces the same way everywhere
    hit.material = &material;
    return true;
}

Plane::~Plane()
{
}
