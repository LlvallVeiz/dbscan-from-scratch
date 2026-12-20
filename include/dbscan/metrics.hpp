#pragma once
#include <vector>
namespace dbscan {
// Adjusted Rand Index (Hubert & Arabie 1985), implemented from the
// contingency-table formula. 1 = identical partitions (up to label names),
// ~0 = chance-level agreement, negative = worse than chance.
// Noise label -1 is treated as an ordinary class here (documented choice).
double adjusted_rand_index(const std::vector<int>& truth, const std::vector<int>& pred);

// Mean silhouette over non-noise points (label >= 0). Singleton clusters
// contribute 0. Returns NaN if fewer than 2 clusters are present.
double silhouette(const std::vector<struct Point>& pts, const std::vector<int>& labels);
} // namespace dbscan
