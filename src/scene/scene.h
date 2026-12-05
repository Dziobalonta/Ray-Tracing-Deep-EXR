#pragma once

#include "core/ray.h"
#include "scene/hit.h"
#include "scene/shape.h"

#include <memory>   // unique_ptr
#include <vector>

class Scene
{
private:
  std::vector<std::unique_ptr<Shape>> shapes;

public:
  Scene(/* args */);
  ~Scene();

  void add(std::unique_ptr<Shape> shape);

  bool intersect(const Ray& r, double tMin, double tMax, Hit& hit) const;
};
