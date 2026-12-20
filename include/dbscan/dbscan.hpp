#pragma once
#include <vector>
#include "dbscan/point.hpp"
namespace dbscan {

enum class PointType { Core, Border, Noise };
enum class NeighborMethod { BruteForce, Grid };

struct Result {
  std::vector<int> labels;        // -1 = noise, >=0 = cluster id
  std::vector<PointType> types;   // per-point core/border/noise
  int n_clusters = 0;
  int n_noise = 0;
  int n_core = 0;
  int n_border = 0;
};

// Indices of points within eps of points[i] (including i itself), sorted ascending.
// minPts convention (Ester et al. 1996; scikit-learn): the point itself counts.
std::vector<int> neighbors_bruteforce(const std::vector<Point>& pts, int i, double eps);
std::vector<std::vector<int>> all_neighbors(const std::vector<Point>& pts, double eps,
                                            NeighborMethod method);

// DBSCAN: a point is core if its eps-neighborhood holds >= min_pts points.
// Clusters are maximal density-connected sets of core points plus their
// reachable border points; everything else is noise (-1).
Result run_dbscan(const std::vector<Point>& pts, double eps, int min_pts,
                  NeighborMethod method = NeighborMethod::Grid);

} // namespace dbscan
