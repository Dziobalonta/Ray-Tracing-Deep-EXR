#include <iostream>
#include <exception>
#include <memory>
#include <chrono>
#include <locale>
#include <iomanip>   // setw, setprecision

#include "app/window.h"
#include "core/vec3.h"
#include "core/framebuffer.h"
#include "scene/camera.h"
#include "scene/sphere.h"
#include "scene/scene.h"
#include "scene/plane.h"
#include "core/constants.h"
#include "scene/light.h"
#include "render/shading.h"
#include "render/renderer.h"
#include "core/settings.h"


const int width = 800;
const int height = 450;

Framebuffer fb(width, height);

// Number format: group digits by 3, separated by a space (1 015 233)
struct SpaceSeparator : std::numpunct<char>
{
  char do_thousands_sep() const override { return ' '; } // the separator character
  std::string do_grouping() const override { return "\3"; } // groups of 3 digits
};

int main() {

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
  scene.addLight({point3(2, 4, 0), color(1, 1, 1), 1.0});


  traceRayCount = 0;
  shadowRayCount = 0;
  primaryRayCount = 0;

  RenderSettings whitted;
  RenderSettings cook;

  cook.method = Method::Cook;
  cook.samples = 5;

  auto start = std::chrono::steady_clock::now();
  render(scene,cam,fb,whitted);
  auto end = std::chrono::steady_clock::now();

  std::chrono::duration<double> elapsed = end - start;

  std::cout.imbue(std::locale(std::cout.getloc(), new SpaceSeparator));
  std::cout << std::fixed << std::setprecision(3);   // 3 decimals for doubles

  std::cout << std::left  << std::setw(16) << "Render time:"
            << std::right << std::setw(12) << elapsed.count() << " s\n";
  std::cout << std::left  << std::setw(16) << "Total rays:"
            << std::right << std::setw(12) << traceRayCount + shadowRayCount << "\n";
  std::cout << std::left  << std::setw(16) << "Primary rays:" // from cam
            << std::right << std::setw(12) << primaryRayCount << "\n";
  std::cout << std::left  << std::setw(16) << "Secondary rays:" // reflected + refracted
            << std::right << std::setw(12) << traceRayCount - primaryRayCount << "\n";
  std::cout << std::left  << std::setw(16) << "Shadow rays:"
            << std::right << std::setw(12) << shadowRayCount << "\n";
  std::cout << std::left  << std::setw(16) << "Rays per pixel:"
            << std::right << std::setw(12) << double(traceRayCount + shadowRayCount) / (width * height) << "\n";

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