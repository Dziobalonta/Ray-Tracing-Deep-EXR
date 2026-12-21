#include "render/renderer.h"
#include "render/shading.h"
#include "core/constants.h"
#include "core/random.h"
#include "core/settings.h"

#include <cmath> // abs
#include <vector>

// Checks if 2 colors differs more than a treshold
static bool similar(const color& a, const color& b)
{
  return std::abs(a.x - b.x) < AAThreshold &&
         std::abs(a.y - b.y) < AAThreshold &&
         std::abs(a.z - b.z) < AAThreshold;
}

// Whitted 1980, adaptive anti-aliasing
// shoot 4 rays in the corners of the pixel
// if color differs more than treshold subdivde more
//   c00 ----------- c10
//    |               |
//    |               |
//    |               |
//   c01 ----------- c11
// Square with top-left corner (x, y) and side 'size', in pixel coordinates
// c00 = top-left,    c10 = top-right
// c01 = bottom-left, c11 = bottom-right
static color sampleSquare(const Scene& scene, const Camera& camera,
                          double x, double y, double size,
                          color c00, color c10, color c01, color c11, int level, const RenderSettings& settings)
{

  // Corners nearly equal - return average
  bool nearlyEqual = similar(c00, c10) && similar(c00, c01) && similar(c00, c11);
  if (nearlyEqual || level >= MaxAALevel) {
    return (c00 + c10 + c01 + c11) / 4.0;
  }

  // Otherwise split into 4 smaller squares. That needs 5 new sample points:
  //   c00 --- top --- c10
  //    |       |       |
  //  left -- centre -- right
  //    |       |       |
  //   c01 -- bottom -- c11
  double half = size / 2.0;
  color top    = trace(camera.getRay(x + half, y),        scene, settings, settings.maxDepth);
  color left   = trace(camera.getRay(x,        y + half), scene, settings, settings.maxDepth);
  color centre = trace(camera.getRay(x + half, y + half), scene, settings, settings.maxDepth);
  color right  = trace(camera.getRay(x + size, y + half), scene, settings, settings.maxDepth);
  color bottom = trace(camera.getRay(x + half, y + size), scene, settings, settings.maxDepth);
  primaryRayCount += 5;

  // Each quarter has equal area → the weighted sum is the plain average
  color sum = sampleSquare(scene, camera, x,        y,        half, c00,  top,    left,   centre, level + 1, settings)
            + sampleSquare(scene, camera, x + half, y,        half, top,  c10,    centre, right,  level + 1, settings)
            + sampleSquare(scene, camera, x,        y + half, half, left, centre, c01,    bottom, level + 1, settings)
            + sampleSquare(scene, camera, x + half, y + half, half, centre, right, bottom, c11,   level + 1, settings);

  return sum / 4.0;
}

// Whitted (1980): Renders as with Adaptive AA
// rays at pixel corners, subdivide where they differ
void renderWhittedAdaptive(const Scene& scene, const Camera& camera, Framebuffer& fb, const RenderSettings& settings)
{
  int w = fb.width();
  int h = fb.height();

  // Trace one ray at every pixel corner: a (w+1) by (h+1) grid shared by neighbouring pixels
  std::vector<color> corners((w + 1) * (h + 1));

  for (int y = 0; y <= h; y++) {
    for (int x = 0; x <= w; x++) {
      corners[y * (w + 1) + x] = trace(camera.getRay(x, y), scene, settings, settings.maxDepth);
      primaryRayCount++;
    }
  }

  // Each pixel: start from its 4 corners and subdivide where needed
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {

      color c00 = corners[ y      * (w + 1) + x    ];
      color c10 = corners[ y      * (w + 1) + x + 1];
      color c01 = corners[(y + 1) * (w + 1) + x    ];
      color c11 = corners[(y + 1) * (w + 1) + x + 1];
      fb.setPixel(x, y, sampleSquare(scene, camera, x, y, 1.0, c00, c10, c01, c11, 0, settings));

    }
  }
}

// Cook 1984: NxN Distributed rays per pixel (each ray gets its own random light point, lens point, ...)
void renderDistributed(const Scene& scene, const Camera& camera, Framebuffer& fb, const RenderSettings& settings)
{
  int n = settings.samples;
  for (int y = 0; y < fb.height(); y++) {
      for (int x = 0; x < fb.width(); x++) {

        color sum(0.0, 0.0, 0.0);

        // Split the pixel into NxN cells, shoot one ray through a random point in each cell
        for (int sy = 0; sy < n; sy++) {
          for (int sx = 0; sx < n; sx++) {
            double px = x + (sx + random01()) / n;
            double py = y + (sy + random01()) / n;

            primaryRayCount++;
            sum += trace(camera.getRay(px, py), scene, settings, settings.maxDepth);
          }
        }

        fb.setPixel(x, y, sum / double(n * n)); // average of all NxN rays
      }
    }
}

void render(const Scene &scene, const Camera &camera, Framebuffer &fb, const RenderSettings &settings)
{
  if (settings.method == Method::Whitted)
  {
    renderWhittedAdaptive(scene, camera, fb, settings);
  } else {
    renderDistributed(scene, camera, fb, settings);
  }
  
}
