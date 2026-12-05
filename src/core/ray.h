#pragma once

#include "core/vec3.h"

struct ray
{
  point3 origin; // where the ray starts
  vec3 direction; // vector where its going, normalized

  // default constructor which takes no arguments
  constexpr ray() = default;
  // default constructor
  constexpr ray(const point3& o, const vec3& d): origin(o), direction(d) {}

  // Point on the ray after moving 'steps' along it.
  // Because 'direction' is normalized (length 1), 'steps' is the real distance
  // from the origin.
  point3 at(double steps) const {
    vec3 offset = direction * steps;
    point3 position = origin + offset;
    return position;
  }
};
