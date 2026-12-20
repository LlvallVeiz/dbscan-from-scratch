#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <vector>
#include "dbscan/dbscan.hpp"
#include "dbscan/datasets.hpp"
#include "dbscan/kmeans.hpp"
#include "dbscan/metrics.hpp"
#include "dbscan/rng.hpp"
using namespace dbscan;
static int passed=0, failed=0;
#define CHECK(cond,msg) do{ if(cond){++passed;} else {++failed; std::printf("FAIL: %s (line %d)\n",msg,__LINE__);} }while(0)
#define CHECK_NEAR(a,b,tol,msg) CHECK(std::fabs((a)-(b))<=(tol),msg)

int main(){
  // 1) Hand-checkable tiny set, eps=0.25, minPts=4 (self counts).
  // Square (0,0)(.1,0)(0,.1)(.1,.1): each sees all 4 square points -> core.
  // (0.30,0.05): sees itself + (.1,0)+(.1,.1) = 3 < 4 -> border of cluster 0.
  // (5,5): sees only itself -> noise.
  std::vector<Point> tiny={{0,0},{0.1,0},{0,0.1},{0.1,0.1},{0.30,0.05},{5,5}};
  auto r = run_dbscan(tiny,0.25,4);
  CHECK(r.n_clusters==1,"tiny: one cluster");
  CHECK(r.types[0]==PointType::Core && r.types[3]==PointType::Core,"tiny: square points core");
  CHECK(r.types[4]==PointType::Border && r.labels[4]==0,"tiny: (0.30,0.05) border in cluster 0");
  CHECK(r.types[5]==PointType::Noise && r.labels[5]==-1,"tiny: (5,5) noise");
  CHECK(r.n_core==4 && r.n_border==1 && r.n_noise==1,"tiny: counts 4/1/1");

  // 2) Two separated dense groups -> two clusters, no noise.
  std::vector<Point> two;
  for(int i=0;i<5;++i) two.push_back({0.05*i,0});
  for(int i=0;i<5;++i) two.push_back({10+0.05*i,10});
  auto r2=run_dbscan(two,0.3,3);
  CHECK(r2.n_clusters==2 && r2.n_noise==0,"two groups -> 2 clusters");
  CHECK(r2.labels[0]!=r2.labels[9],"two groups: different labels");

  // 3) Sparse points, small eps -> everything noise.
  std::vector<Point> sparse={{0,0},{2,0},{4,0},{6,0}};
  auto r3=run_dbscan(sparse,0.5,2);
  CHECK(r3.n_clusters==0 && r3.n_noise==4,"sparse -> all noise");

  // 4) minPts=1: every point core; clusters = eps-connected components.
  auto r4=run_dbscan(sparse,2.5,1);
  CHECK(r4.n_clusters==1 && r4.n_core==4,"minPts=1 chain -> 1 cluster, all core");

  // 5) Chain density-connection: endpoints far apart, linked via core chain.
  std::vector<Point> chain;
  for(int i=0;i<10;++i) chain.push_back({0.2*i,0});
  auto r5=run_dbscan(chain,0.25,3);
  CHECK(r5.n_clusters==1,"chain -> single density-connected cluster");

  // 6) Grid acceleration == brute force, neighbor sets and final labels.
  Rng rng(99); std::vector<Point> pts;
  for(int i=0;i<400;++i) pts.push_back({rng.uniform(-3,3),rng.uniform(-3,3)});
  for(double eps : {0.1,0.35,0.8}){
    auto a=all_neighbors(pts,eps,NeighborMethod::BruteForce);
    auto b=all_neighbors(pts,eps,NeighborMethod::Grid);
    CHECK(a==b,"grid neighbor sets == brute force");
    auto ra=run_dbscan(pts,eps,4,NeighborMethod::BruteForce);
    auto rb=run_dbscan(pts,eps,4,NeighborMethod::Grid);
    CHECK(ra.labels==rb.labels,"grid labels == brute-force labels");
  }

  // 7) ARI known values.
  CHECK_NEAR(adjusted_rand_index({0,0,1,1},{0,0,1,1}),1.0,1e-12,"ARI identical = 1");
  CHECK_NEAR(adjusted_rand_index({0,0,1,1},{1,1,0,0}),1.0,1e-12,"ARI label permutation = 1");
  CHECK_NEAR(adjusted_rand_index({0,0,1,1},{0,1,0,1}),-0.5,1e-12,"ARI crossed 2x2 = -0.5");
  CHECK_NEAR(adjusted_rand_index({0,0,0,0},{0,0,0,0}),1.0,1e-12,"ARI single cluster = 1");

  // 8) Silhouette: two tight far-apart clusters -> close to 1.
  std::vector<Point> tight={{0,0},{0.01,0},{0,0.01},{10,10},{10.01,10},{10,10.01}};
  double sil=silhouette(tight,{0,0,0,1,1,1});
  CHECK(sil>0.99,"silhouette tight clusters > 0.99");
  CHECK(std::isnan(silhouette(tight,{0,0,0,0,0,0})),"silhouette 1 cluster = NaN");

  // 9) Datasets: sizes, determinism.
  auto m1=make_moons(), m2=make_moons();
  CHECK(m1.points.size()==300,"moons n=300");
  CHECK(m1.points[0].x==m2.points[0].x && m1.points[299].y==m2.points[299].y,"moons deterministic");
  auto bl=make_blobs_with_noise();
  CHECK(bl.points.size()==280,"blobs n=280");
  int noise_truth=0; for(int l:bl.labels) if(l==-1) ++noise_truth;
  CHECK(noise_truth==40,"blobs injected noise = 40");

  // 10) End-to-end quality + k-means contrast on moons.
  auto rm=run_dbscan(m1.points,0.25,5);
  double ari_d=adjusted_rand_index(m1.labels,rm.labels);
  double ari_k=adjusted_rand_index(m1.labels,kmeans_lite(m1.points,2));
  std::printf("moons: DBSCAN ARI=%.3f clusters=%d noise=%d | k-means ARI=%.3f\n",
              ari_d,rm.n_clusters,rm.n_noise,ari_k);
  CHECK(rm.n_clusters==2,"moons -> 2 clusters");
  CHECK(ari_d>0.85,"moons DBSCAN ARI > 0.85");
  CHECK(ari_k<ari_d-0.2,"k-means clearly worse than DBSCAN on moons");

  auto rb2=run_dbscan(bl.points,0.6,5);
  std::printf("blobs: ARI=%.3f clusters=%d noise=%d (40 injected)\n",
              adjusted_rand_index(bl.labels,rb2.labels),rb2.n_clusters,rb2.n_noise);
  CHECK(rb2.n_clusters==3,"blobs -> 3 clusters");

  // 11) Varying density: best single-eps ARI stays well below moons quality.
  auto vd=make_varying_density(); double best=-1;
  for(double eps=0.1;eps<=1.5;eps+=0.05){
    auto rv=run_dbscan(vd.points,eps,5);
    best=std::max(best,adjusted_rand_index(vd.labels,rv.labels));
  }
  std::printf("varying-density: best ARI over eps sweep = %.3f\n",best);
  CHECK(best<0.95,"varying density: no eps reaches near-perfect ARI");

  // 12) Validation.
  bool threw=false; try{ run_dbscan(tiny,0.0,3); }catch(const std::invalid_argument&){ threw=true; }
  CHECK(threw,"eps=0 throws");
  threw=false; try{ run_dbscan(tiny,0.3,0); }catch(const std::invalid_argument&){ threw=true; }
  CHECK(threw,"min_pts=0 throws");

  std::printf("%d passed, %d failed\n",passed,failed);
  return failed?1:0;
}
