# Design

## Modules

| File | Responsibility |
|---|---|
| `include/dbscan/point.hpp` | 2-D point + Euclidean distance |
| `include/dbscan/rng.hpp` | Deterministic splitmix64 RNG (uniform + Box–Muller normal) |
| `include/dbscan/dbscan.hpp`, `src/dbscan.cpp` | Core/border/noise classification, cluster expansion, neighbor queries |
| `include/dbscan/metrics.hpp`, `src/metrics.cpp` | Adjusted Rand Index, silhouette (from scratch) |
| `include/dbscan/datasets.hpp`, `src/datasets.cpp` | Moons, blobs+noise, varying-density synthetic data |
| `include/dbscan/kmeans.hpp`, `src/kmeans.cpp` | Minimal Lloyd's k-means for contrast |
| `src/main.cpp` | CLI demo: reports, eps sweep, ASCII scatter |
| `examples/sensitivity_sweep.cpp` | eps × minPts grid as CSV |

## Algorithm

1. Compute every point's eps-neighborhood (self included).
2. Core point: neighborhood size ≥ `min_pts`.
3. Scan points in index order; from each unvisited core point, BFS-expand:
   neighbors join the cluster, and core neighbors expand further. Non-core
   neighbors become border points and do not expand.
4. Points never reached stay noise (`-1`); a point first seen as tentative
   noise can still become border when a cluster reaches it.

This is exactly Ester et al.'s density-connected maximal set construction.

## Neighbor acceleration

- `BruteForce`: O(n²) all-pairs, the reference.
- `Grid`: uniform grid with cell size `eps`; a query only scans its own cell
  and the 8 surrounding cells (any point within `eps` must lie there).
  Results are sorted so neighbor lists — and therefore labels — are bit-for-bit
  identical to brute force; the tests assert this equality at three `eps`
  values on 400 random points. Worst case is still O(n²) when all points fall
  into a few cells; a kd-tree would bound that better but adds complexity the
  cross-check does not need.

## Conventions

- `min_pts` counts the point itself (Ester et al.; scikit-learn `min_samples`).
- ARI treats noise `-1` as an ordinary class, so "correctly calling noise
  noise" is rewarded; silhouette excludes noise points (they belong to no
  cluster) and gives singleton clusters s(i)=0.
- All randomness flows from seeded splitmix64: identical output everywhere.
