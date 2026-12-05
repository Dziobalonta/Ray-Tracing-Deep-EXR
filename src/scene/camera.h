#pragma once

#include "core/ray.h"
#include "core/vec3.h"

class Camera
{
private:
  point3 origin; // position in space
  vec3 forward, right, up; // camera axes
  double viewportWidth = 0.0;
  double viewportHeight = 0.0;
  int imageWidth = 0;
  int imageHeight = 0;

public:
  // focalLength_mm: lens focal length
  // sensorWidth_mm: 36 = full-frame sensor, industry standard
  Camera(const point3& position, const point3& lookAt, const vec3& worldUp,
    int imageWidth, int imageHeight,
    double focalLength_mm, double sensorWidth_mm = 36.0);
 
  ~Camera();

  // Ray from the camera through a point on the image, given in pixels
  // px, py: position in pixels (x + 0.5, y + 0.5; for the pixel's centre)
  Ray getRay(double pixelX, double pixelY) const;

};

