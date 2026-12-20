#pragma once

#include "core/vec3.h"

struct Light
{
  point3 position;
  color intensity = color(1,1,1);

  // 0 = point light (hard shadows)
  // > 0 = area light (penumbras)
  double size = 0.0;
};
