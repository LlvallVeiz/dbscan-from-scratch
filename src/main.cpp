#include <cstdio>
#include <string>
#include <vector>
#include "dbscan/dbscan.hpp"
#include "dbscan/datasets.hpp"
#include "dbscan/kmeans.hpp"
#include "dbscan/metrics.hpp"
using namespace dbscan;

static void report(const Dataset& d, double eps, int min_pts){
  auto r = run_dbscan(d.points, eps, min_pts);
  std::printf("%-16s n=%3zu eps=%.2f minPts=%d -> clusters=%d core=%d border=%d noise=%d  ARI=%.3f  silhouette=%.3f\n",
    d.name.c_str(), d.points.size(), eps, min_pts, r.n_clusters, r.n_core, r.n_border,
    r.n_noise, adjusted_rand_index(d.labels, r.labels), silhouette(d.points, r.labels));
}

static void ascii_plot(const Dataset& d, const std::vector<int>& labels){
  const int W=64,H=22;
  double x0=1e9,x1=-1e9,y0=1e9,y1=-1e9;
  for(auto& p:d.points){ x0=std::min(x0,p.x);x1=std::max(x1,p.x);y0=std::min(y0,p.y);y1=std::max(y1,p.y); }
  std::vector<std::string> grid(H, std::string(W,' '));
  for(std::size_t i=0;i<d.points.size();++i){
    int cx=(int)((d.points[i].x-x0)/(x1-x0)*(W-1));
    int cy=(int)((d.points[i].y-y0)/(y1-y0)*(H-1));
    grid[H-1-cy][cx] = labels[i]<0 ? 'x' : char('0'+labels[i]%10);
  }
  for(auto& row:grid) std::printf("  %s\n", row.c_str());
}

int main(){
  auto moons = make_moons();
  auto blobs = make_blobs_with_noise();
  auto vary  = make_varying_density();
  std::printf("== DBSCAN from scratch ==\n");
  report(moons, 0.25, 5);
  report(blobs, 0.60, 5);
  std::printf("-- varying density: no single eps fits both clusters --\n");
  for(double eps : {0.15,0.20,0.35,0.50}) report(vary, eps, 5);
  std::printf("-- contrast: k-means (k=2) on moons --\n");
  auto km = kmeans_lite(moons.points, 2);
  std::printf("k-means moons    ARI=%.3f (convex clusters cut through the moons)\n",
              adjusted_rand_index(moons.labels, km));
  std::printf("-- eps sensitivity on moons (minPts=5) --\n");
  for(double eps : {0.08,0.12,0.16,0.20,0.25,0.30,0.40,0.60}) report(moons, eps, 5);
  std::printf("-- moons clusters (0/1 = cluster, x = noise) --\n");
  ascii_plot(moons, run_dbscan(moons.points,0.25,5).labels);
  return 0;
}
