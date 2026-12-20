#include "scene/camera.h"

Camera::Camera(const point3& position, const point3& lookAt, const vec3& worldUp,
              int imageWidth, int imageHeight,
              double focalLength_mm, double sensorWidth_mm)
    : origin(position), imageWidth(imageWidth), imageHeight(imageHeight)
{
  // Camera axes
  forward = normalize(lookAt - position); // to look at
  right = normalize(cross(forward, worldUp)); // right
  up = cross(right, forward); // up

  viewportWidth = sensorWidth_mm / focalLength_mm;
  viewportHeight = viewportWidth * (double(imageHeight) / imageWidth);
}

// TODO: Add Depth of Field
Ray Camera::getRay(double pixelX, double pixelY) const {
  // Where on the image are we? 0..1, independent of resolution
  double posX = pixelX / imageWidth;  // 0 = left edge,  1 = right edge
  double posY = pixelY / imageHeight; // 0 = top edge,   1 = bottom edge

  double offsetRight = (posX - 0.5) * viewportWidth;
  double offsetUp = (0.5 - posY) * viewportHeight;

  point3 pointOnViewport = origin + forward + offsetRight * right + offsetUp * up;

  //  conversion from unit-length direction, so ray distance = real distance in the scene
  vec3 direction = normalize(pointOnViewport - origin);

  return Ray(origin, direction);
}

Camera::~Camera() {}
