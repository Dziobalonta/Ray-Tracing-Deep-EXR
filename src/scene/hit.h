#pragma once

#include "core/vec3.h"
#include "scene/material.h"

struct Hit
{
  double t = 0.0; // distance along the ray
  point3 point; // where the ray hit
  vec3 normal; // unit vector, perpendicular to the surface, pointing outward
  const Material* material = nullptr; // material of the surface that was hit
};
