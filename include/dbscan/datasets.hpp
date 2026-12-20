#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include "dbscan/point.hpp"
namespace dbscan {
struct Dataset {
  std::string name;
  std::vector<Point> points;
  std::vector<int> labels; // ground truth; -1 = injected noise
};
// Two interleaving semicircles (like sklearn make_moons), Gaussian jitter.
Dataset make_moons(int n=300, double noise=0.08, std::uint64_t seed=42);
// Three Gaussian blobs plus uniformly scattered noise points (label -1).
Dataset make_blobs_with_noise(int per_blob=80, int n_noise=40, std::uint64_t seed=7);
// One dense + one sparse cluster: the classic case a single eps cannot fit.
Dataset make_varying_density(int n_each=100, std::uint64_t seed=11);
} // namespace dbscan
