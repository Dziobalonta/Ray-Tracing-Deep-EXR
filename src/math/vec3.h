#pragma once

#include <cmath>
#include <ostream>

struct vec3
{
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;

  // constexpr - can also run at compile time

  // default constructor which takes no arguments. It allows: vec3 v; // -> (0, 0, 0)
  constexpr vec3() = default;
  // default constructor
  constexpr vec3(double _x, double _y, double _z): x(_x), y(_y), z(_z) {}

  //  ---=== OPERATORS ===---
  constexpr vec3 operator-() const { return {-x, -y, -z}; }

  // Vec Add
  constexpr vec3& operator+=(const vec3& v)
  { 
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }

  // Vec Sub 
  constexpr vec3& operator-=(const vec3& v)
  { 
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }

  // Vec Mul
  constexpr vec3& operator*=(const vec3& v)
  { 
    x *= v.x;
    y *= v.y;
    z *= v.z;
    return *this;
  }

  //  ---=== LENGTH ===---
  constexpr double lengthSqrt() const { return x * x + y * y + z * z; }
  double length() const { return std::sqrt(lengthSqrt()); }
};

// Point = position, Color = (r, g, b)
// Same type, different meaning
using point3 = vec3;
using color  = vec3;

// Vec Add, Sub, Mul (needs to be outside struct)
constexpr vec3 operator+(const vec3& a, const vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
constexpr vec3 operator-(const vec3& a, const vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
constexpr vec3 operator*(const vec3& a, const vec3& b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }

// Scale by a num
constexpr vec3 operator*(const vec3& v, double s) { return {v.x * s, v.y * s, v.z * s}; }
constexpr vec3 operator*(double s, const vec3& v) { return v * s; }
constexpr vec3 operator/(const vec3& v, double s) { return v * (1.0 / s); }

// Vector math
  constexpr double dot(const vec3& a, const vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
  }

    constexpr vec3 cross(const vec3& a, const vec3& b) {
    return {a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x };
  }

  // inline - this function will appear in several files, all identical, keep one 
  inline vec3 normalize(const vec3& v) {
    return v / v.length();
  }

  //  ---=== PRINTING ===---
  inline std::ostream& operator<<(std::ostream& os, const vec3& v) {
      return os << '(' << v.x << ", " << v.y << ", " << v.z << ')';
  }
