#pragma once
#include <cstdint>
#include <vector>
#include "dbscan/point.hpp"
namespace dbscan {
// Minimal Lloyd's k-means (deterministic seeded init) used only as a
// contrast: it assumes convex, similarly-sized clusters and assigns
// every point, so it cannot follow the moons or label noise.
std::vector<int> kmeans_lite(const std::vector<Point>& pts, int k,
                             std::uint64_t seed=3, int max_iter=100);
} // namespace dbscan
