#include <iostream>
#include <exception>

#include "app/window.h"
#include "core/vec3.h"
#include "core/framebuffer.h"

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

  try {
    Window window("RTEngineDeepEXR", width, height);

    while (window.isOpen()) {
      window.pollEvents();   // events
      window.present(fb);      // draw + show
    }
  }   // destructor runs, SDL is cleaned up
  catch (const std::exception& e) {
      std::cerr << e.what() << std::endl;
      return 1;
  }
  
  return 0;
}