# Minimum CMake version, Must be the first line
cmake_minimum_required(VERSION 3.20)

# Project name and language, CXX = C++
project(RTEngineDeepEXR LANGUAGES CXX)

# Use C++20, and fail if otherwise
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Write compile_commands.json so VS Code understands code
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# If you don't choose a build type, use Release (optimised = fast ray tracing)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Find the SDL3 library installed on the system. REQUIRED = stop with an error if missing
find_package(SDL3 REQUIRED)

# The program: its name, and the .cpp files its built from
# Add a new .cpp files to this list.
add_executable(app
  src/main.cpp
  src/app/window.cpp
  src/core/framebuffer.cpp
  src/core/image_io.cpp
  src/scene/camera.cpp
  src/scene/sphere.cpp
  src/scene/scene.cpp
  src/scene/plane.cpp
  src/render/whitted.cpp
)

# Turn on compiler warnings for our code
target_compile_options(app PRIVATE -Wall -Wextra -Wpedantic)

# Link SDL3. This also tells the compiler where SDLs headers are
target_link_libraries(app PRIVATE SDL3::SDL3)

target_include_directories(app PRIVATE src)
target_include_directories(app SYSTEM PRIVATE third_party)