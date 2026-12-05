#include "scene.h"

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
