#include "scene.h"

void Scene::add(std::unique_ptr<Shape> shape){
  // move instead of copy, push_back copies at default
  shapes.push_back(std::move(shape));
}


bool Scene::intersect(const Ray &r, double tMin, double tMax, Hit &hit) const
{
  bool hitAnything = false;
  double closestNow = tMax;
  
  for (const auto& shape : shapes) {

    Hit candidate;
    // Only accept hits nearer than the best one so far
    if (shape->intersect(r, tMin, closestNow, candidate))
    {
      hitAnything = true;
      closestNow = candidate.t;
      hit = candidate;
    } 
  }
  return hitAnything;
}

Scene::Scene()
{
}

Scene::~Scene()
{
}
