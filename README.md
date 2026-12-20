# DBSCAN from Scratch (C++17)

Density-based clustering implemented from first principles — core, border, and
noise points, density-connected cluster expansion, brute-force and grid-accelerated
eps-neighborhood queries with an exact cross-check, plus Adjusted Rand Index and
silhouette metrics written from scratch. Keywords: DBSCAN, density-based clustering,
unsupervised learning, machine learning from scratch, C++17, spatial index,
Adjusted Rand Index, silhouette score, anomaly/noise detection.

Built by [Muhammad Rivaldy Pratama](https://github.com/LlvallVeiz) (LlvallVeiz).

Unlike k-means, DBSCAN (Ester et al., KDD 1996) does not assume convex clusters
and does not force every point into a cluster: points in sparse regions are
labelled noise (`-1`). This repo implements the algorithm, its metrics, and its
failure modes on synthetic data — moons, Gaussian blobs with injected noise, and
a varying-density pair that no single `eps` can fit.

## Results (actual run, deterministic seeds)

| Dataset | n | eps | minPts | Clusters | Core/Border/Noise | ARI | Silhouette |
|---|---|---|---|---|---|---|---|
| moons | 300 | 0.25 | 5 | 2 | 298/2/0 | **1.000** | 0.320 |
| blobs + noise | 280 | 0.60 | 5 | 3 | 237/10/33 | **0.933** | 0.808 |
| varying density | 200 | 0.15 | 5 | 2 | 97/8/95 | 0.913 | 0.885 |
| varying density | 200 | 0.35 | 5 | 2 | 167/17/16 | 0.657 | 0.678 |
| varying density | 200 | 0.50 | 5 | 1 (merged) | 188/9/3 | 0.001 | n/a |
| moons, k-means k=2 (contrast) | 300 | — | — | 2 | — | 0.215 | — |

Read the varying-density rows together: at `eps=0.15` ARI looks high only
because the sparse cluster is almost entirely discarded as noise (95 of 200
points); widening `eps` to capture it merges both clusters by `eps=0.50`.
That is DBSCAN's single-density assumption failing, shown numerically.
On moons, DBSCAN recovers both crescents perfectly (ARI 1.000) where the
in-project k-means-lite cuts through them (ARI 0.215).

Eps sensitivity on moons (minPts=5) is sharp: ARI 0.065 at eps=0.08
(23 fragments, 109 noise), 0.987 at 0.16, 1.000 at 0.20–0.25, then the moons
merge into one cluster at 0.30 (ARI 0.000). Full sweep: `make demo`.

## Skills demonstrated

- Density-based clustering from the original definitions (core/border/noise,
  density-reachability, maximal density-connected sets)
- Spatial indexing: uniform-grid neighbor search proven identical to brute force
- Cluster-validity metrics from scratch (ARI contingency formula, silhouette)
- Synthetic benchmark design, including a deliberate failure case
- Deterministic seeded RNG (splitmix64) for reproducible experiments
- Hand-checkable unit tests (known core/border/noise sets, known ARI values)
- Modern C++17, Makefile build, zero external dependencies

## Usage

```bash
make test   # 33 checks: tiny hand-verified sets, grid==brute-force, ARI values, end-to-end
make demo   # dataset reports, eps sensitivity, ASCII scatter, eps x minPts CSV sweep
make clean
```

Requires only a C++17 compiler (`g++` by default; override with `CXX=clang++`).

## Example output (real, trimmed)

```
== DBSCAN from scratch ==
moons            n=300 eps=0.25 minPts=5 -> clusters=2 core=298 border=2 noise=0  ARI=1.000  silhouette=0.320
blobs+noise      n=280 eps=0.60 minPts=5 -> clusters=3 core=237 border=10 noise=33  ARI=0.933  silhouette=0.808
-- varying density: no single eps fits both clusters --
varying-density  n=200 eps=0.15 minPts=5 -> clusters=2 core=97 border=8 noise=95  ARI=0.913  silhouette=0.885
varying-density  n=200 eps=0.35 minPts=5 -> clusters=2 core=167 border=17 noise=16  ARI=0.657  silhouette=0.678
varying-density  n=200 eps=0.50 minPts=5 -> clusters=1 core=188 border=9 noise=3  ARI=0.001  silhouette=nan
-- contrast: k-means (k=2) on moons --
k-means moons    ARI=0.215 (convex clusters cut through the moons)
```

`silhouette=nan` is by design when fewer than two clusters exist.

## Structure

```
include/dbscan/   point, rng, dbscan, metrics, datasets, kmeans headers
src/              implementations + main.cpp CLI demo
examples/         eps x minPts sensitivity sweep (CSV)
tests/            hand-checkable test suite (33 checks)
docs/             RESEARCH.md (sources) · DESIGN.md (algorithm & conventions)
Makefile          make test / make demo / make clean
```

## Conventions & limitations

- `minPts` counts the point itself (Ester et al.; scikit-learn `min_samples`).
- **Varying density:** one global `eps` cannot serve clusters of very different
  density (demonstrated above); hierarchical variants such as HDBSCAN address
  this and are out of scope here.
- **eps choice** is data-dependent and the ARI cliff is steep (see sweep);
  no automatic eps selection (e.g. k-distance plot) is implemented.
- **Border points** reachable from two clusters join whichever cluster expands
  first, so their label depends on visit order, not only on the data.
- ARI treats noise `-1` as an ordinary class; silhouette excludes noise points.
  Always read ARI next to the noise count.
- 2-D Euclidean points only; grid acceleration is exact but degrades toward
  O(n²) if most points share a few cells.

Sources and design notes: [docs/RESEARCH.md](docs/RESEARCH.md),
[docs/DESIGN.md](docs/DESIGN.md). License: MIT.
