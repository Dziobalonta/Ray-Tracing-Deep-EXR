#pragma once

#include <limits>

inline constexpr double tMinEpsilon = 1e-3;  // tMin: start rays slightly off the surface (prevents shadow acne)
inline constexpr double ParallelEpsilon = 1e-9;  // ray-plane: treat as parallel below this
inline constexpr double Infinity = std::numeric_limits<double>::infinity();
inline constexpr int MaxDepth = 10; // max number of bounces per ray

inline constexpr int    MaxAALevel  = 3; // subdivide max 3 times
inline constexpr double AAThreshold = 0.1; // colour difference that counts as "not nearly equal"