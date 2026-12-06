#include <iostream>
#include <exception>
#include <memory>

#include "app/window.h"
#include "core/vec3.h"
#include "core/framebuffer.h"
#include "scene/camera.h"
#include "scene/sphere.h"
#include "scene/scene.h"
#include "scene/plane.h"
#include "core/constants.h"
#include "scene/light.h"
#include "render/whitted.h"


const int width = 800;
const int height = 450;

Framebuffer fb(width, height);

int main() {

  vec3 a(1, 0, 0), b(0, 1, 0);
  std::cout << "a + b = " << a + b << std::endl;   // (1, 1, 0)
  std::cout << "dot(a, b) = " << dot(a, b) << std::endl;   // 0  (perpendicular)
  std::cout << "cross(a,b) = " << cross(a, b) << std::endl;   // (0, 0, 1)
  std::cout << "len(3,4,0) = " << vec3(3,4,0).length() << std::endl; // 5
  std::cout << "normalize = " << normalize(vec3(3,4,0)) << std::endl; // (0.6, 0.8, 0)

  point3 origin = point3(0,1,1);
  point3 LookAt = point3(0,0,-10);
  vec3 worldUp = vec3(0,1,0);
  Camera cam(origin, LookAt, worldUp, width, height, 24);

  Material red;
  red.kd = color(0.8, 0.1, 0.1);
  red.Ia = color(0.1, 0.02, 0.02);

  Material grey;
  grey.kd = color(0.6, 0.6, 0.6);

  Material glass;
  glass.kd = color(0.05, 0.05 , 0.05);
  glass.Ia = color(0.0, 0.0, 0.0);
  glass.kn = 1.5;
  glass.kt = 0.85;
  glass.ks = 0.1; 

  Material mirror;
  mirror.kd = color(0.1, 0.1, 0.1);
  mirror.Ia = color(0.0, 0.0, 0.0);
  mirror.ks = 0.8;

  Material glassAirInside;
  glassAirInside.kd = color(0.0, 0.0, 0.0);
  glassAirInside.Ia = color(0.0, 0.0, 0.0);
  glassAirInside.kt = 1.0;          // lets everything through
  glassAirInside.kn = 1.0 / 1.5;    // glass -> air

  Scene scene;
  scene.add(std::make_unique<Sphere>(point3(2.75,0,-5), 1.0, mirror));
  scene.add(std::make_unique<Sphere>(point3(-4,1,-10), 2.0, red));

  scene.add(std::make_unique<Sphere>(point3(0,0.25,-3), 0.5, glass));
  scene.add(std::make_unique<Sphere>(point3(0,0.25,-3), 0.49, glassAirInside));

  scene.add(std::make_unique<Plane>(point3(0,-1,0), vec3(0,1,0), grey));
  scene.addLight({point3(2, 4, 0), color(1, 1, 1)});

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      Ray r = cam.getRay(x + 0.5, y + 0.5); // ray through the centre of pixel (x, y)
      fb.setPixel(x, y, trace(r, scene));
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