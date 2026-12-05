#pragma once

#include "core/vec3.h"


struct Hit
{
  double t = 0.0; // distance along the ray
  point3 point; // where the ray hit
  vec3 normal; // unit vector, perpendicular to the surface, pointing outward
};
