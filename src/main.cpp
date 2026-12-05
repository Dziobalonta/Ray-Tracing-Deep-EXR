#include <iostream>
#include <exception>
#include <limits>
#include <memory>

#include "app/window.h"
#include "core/vec3.h"
#include "core/framebuffer.h"
#include "scene/camera.h"
#include "scene/sphere.h"
#include "scene/scene.h"
#include "scene/plane.h"


const int width = 800;
const int height = 450;

Framebuffer fb(width, height);

// Colour for a ray that hits nothing: blue when pointing up, green when pointing down
color skyColor(const Ray& r) {

  // direction.y is between -1 (straight down) and +1 (straight up)
  // Turning that into a = 0 (down) .. 1 (up)
  double a = 0.5 * (r.direction.y + 1.0);

  color green(0.2, 0.7, 0.3);
  color blue(0.5, 0.7, 1.0);

  // interpolation
  return a * blue + (1.0 - a) * green;
}

int main() {

  vec3 a(1, 0, 0), b(0, 1, 0);
  std::cout << "a + b = " << a + b << std::endl;   // (1, 1, 0)
  std::cout << "dot(a, b) = " << dot(a, b) << std::endl;   // 0  (perpendicular)
  std::cout << "cross(a,b) = " << cross(a, b) << std::endl;   // (0, 0, 1)
  std::cout << "len(3,4,0) = " << vec3(3,4,0).length() << std::endl; // 5
  std::cout << "normalize = " << normalize(vec3(3,4,0)) << std::endl; // (0.6, 0.8, 0)

  point3 origin = point3(0,0,0);
  point3 LookAt = point3(0,0,-1);
  vec3 worldUp = vec3(0,1,0);
  Camera cam(origin, LookAt, worldUp, width, height, 16);

  Scene scene;
  scene.add(std::make_unique<Sphere>(point3(0,0,-3), 1.0));
  scene.add(std::make_unique<Sphere>(point3(30,0,-30), 15.0));
  scene.add(std::make_unique<Plane>(point3(0,-1,0), vec3(0,1,0)));

  const double infinity = std::numeric_limits<double>::infinity();

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      Ray r = cam.getRay(x + 0.5, y + 0.5); // ray through the centre of pixel (x, y)

      Hit hit;
      if (scene.intersect(r, 0.001, infinity, hit)) {
        // normal is -1..1 per axis -> map to 0..1 so it's a visible colour
        color normalColor = 0.5 * (hit.normal + color(1,1,1));
        fb.setPixel(x, y, normalColor);
      }else {
        fb.setPixel(x, y, skyColor(r)); // colour it by where the ray points
      }
      
      
    }
  }

  try {
    Window window("RTEngineDeepEXR", width, height);

    while (window.isOpen()) {
      window.pollEvents(); // events
      window.present(fb); // draw + show
    }
  }   // destructor runs, SDL is cleaned up
  catch (const std::exception& e) {
      std::cerr << e.what() << std::endl;
      return 1;
  }
  
  return 0;
}