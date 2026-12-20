# Research notes

## Primary source

- Ester, M., Kriegel, H.-P., Sander, J., & Xu, X. (1996). *A Density-Based
  Algorithm for Discovering Clusters in Large Spatial Databases with Noise.*
  Proceedings of the 2nd International Conference on Knowledge Discovery and
  Data Mining (KDD-96), AAAI Press, pp. 226–231.
  https://www.aaai.org/Papers/KDD/1996/KDD96-037.pdf
  Definitions used here: eps-neighborhood, core point (at least MinPts points
  in its eps-neighborhood), directly density-reachable, density-reachable,
  density-connected, border point, noise. A cluster is a maximal
  density-connected set.

## Reference behaviour

- scikit-learn `DBSCAN` documentation (parameter semantics: `eps`,
  `min_samples` counts the point itself; noise labelled `-1`; border points
  reachable from two clusters join the first one found):
  https://scikit-learn.org/stable/modules/generated/sklearn.cluster.DBSCAN.html
  and the clustering user guide:
  https://scikit-learn.org/stable/modules/clustering.html#dbscan
  This project mirrors those conventions so results are comparable, but the
  implementation is independent C++17 written from the definitions above.

## Metrics

- Hubert, L., & Arabie, P. (1985). *Comparing partitions.* Journal of
  Classification, 2, 193–218. https://doi.org/10.1007/BF01908075
  Source of the Adjusted Rand Index implemented in `src/metrics.cpp`.
- Rousseeuw, P. J. (1987). *Silhouettes: a graphical aid to the interpretation
  and validation of cluster analysis.* Journal of Computational and Applied
  Mathematics, 20, 53–65. https://doi.org/10.1016/0377-9477(87)90125-7

## Known limitations (from the literature above)

- One global `eps` assumes clusters of similar density; varying-density data
  needs hierarchical variants (e.g. HDBSCAN, not implemented here).
- Border points reachable from two clusters are assigned by visit order, so
  their label is not intrinsic to the data.
- `eps`/`minPts` choice is data-dependent; the sensitivity sweep in
  `examples/` shows how sharply ARI moves with `eps`.
