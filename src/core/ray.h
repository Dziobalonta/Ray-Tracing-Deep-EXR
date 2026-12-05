#pragma once

#include "core/vec3.h"

struct Ray
{
  point3 origin; // where the ray starts
  vec3 direction; // vector where its going, normalized

  // default constructor which takes no arguments
  constexpr Ray() = default;
  // default constructor
  constexpr Ray(const point3& o, const vec3& d): origin(o), direction(d) {}

  // Point on the ray after moving 'steps' along it.
  // Because 'direction' is normalized (length 1), 'steps' is the real distance
  // from the origin.
  point3 at(double steps) const {
    vec3 offset = direction * steps;
    point3 position = origin + offset;
    return position;
  }
};
