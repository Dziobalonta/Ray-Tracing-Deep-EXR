#pragma once

#include "core/ray.h"
#include "scene/hit.h"
#include "scene/shape.h"
#include "scene/light.h"

#include <memory>   // unique_ptr
#include <vector>

class Scene
{
private:
  std::vector<std::unique_ptr<Shape>> shapes;
  std::vector<Light> lights;

public:
  Scene(/* args */);
  ~Scene();

  // move instead of copy, push_back copies at default
  void add(std::unique_ptr<Shape> shape){ shapes.push_back(std::move(shape)); }

  void addLight(const Light& light) { lights.push_back(light); }
  const std::vector<Light>& getLights() const { return lights; }

  bool intersect(const Ray& r, double tMin, double tMax, Hit& hit) const;
};
