#pragma once

#include "core/vec3.h"

struct Light
{
  point3 position;
  color intensity = color(1,1,1);
};
