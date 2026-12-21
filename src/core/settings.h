#pragma once

#include "core/constants.h"

enum class Method {Whitted, Cook};

struct RenderSettings
{
  Method method = Method::Whitted;

  int maxDepth = MaxDepth; // ray tree truncation
  int samples = 4; // Cooks NxN Distributed rays per pixel
  bool keepLightOnTotalInternalReflection = true; // extension: on total internal reflection, send k_t along R (Whitted: T = 0)
};
