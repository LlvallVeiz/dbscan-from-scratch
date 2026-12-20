// eps x minPts sweep on blobs+noise: prints ARI / clusters / noise as CSV.
#include <cstdio>
#include "dbscan/dbscan.hpp"
#include "dbscan/datasets.hpp"
#include "dbscan/metrics.hpp"
using namespace dbscan;
int main(){
  auto d = make_blobs_with_noise();
  std::printf("eps,min_pts,clusters,noise,ari\n");
  for(double eps : {0.3,0.45,0.6,0.8,1.0,1.4})
    for(int mp : {3,5,8,12}){
      auto r = run_dbscan(d.points, eps, mp);
      std::printf("%.2f,%d,%d,%d,%.3f\n", eps, mp, r.n_clusters, r.n_noise,
                  adjusted_rand_index(d.labels, r.labels));
    }
  return 0;
}
