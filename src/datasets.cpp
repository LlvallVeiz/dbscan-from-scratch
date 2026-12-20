#include "dbscan/datasets.hpp"
#include "dbscan/rng.hpp"
#include <cmath>
namespace dbscan {

Dataset make_moons(int n, double noise, std::uint64_t seed){
  Rng rng(seed); Dataset d; d.name="moons";
  int n_upper = n/2, n_lower = n-n_upper;
  for(int i=0;i<n_upper;++i){
    double t = M_PI * (n_upper>1 ? (double)i/(n_upper-1) : 0.0);
    d.points.push_back({std::cos(t)+noise*rng.normal(), std::sin(t)+noise*rng.normal()});
    d.labels.push_back(0);
  }
  for(int i=0;i<n_lower;++i){
    double t = M_PI * (n_lower>1 ? (double)i/(n_lower-1) : 0.0);
    d.points.push_back({1.0-std::cos(t)+noise*rng.normal(),
                        0.5-std::sin(t)+noise*rng.normal()});
    d.labels.push_back(1);
  }
  return d;
}

Dataset make_blobs_with_noise(int per_blob, int n_noise, std::uint64_t seed){
  Rng rng(seed); Dataset d; d.name="blobs+noise";
  const double centers[3][2] = {{0,0},{4,4},{0,5}};
  for(int c=0;c<3;++c)
    for(int i=0;i<per_blob;++i){
      d.points.push_back({centers[c][0]+0.45*rng.normal(),
                          centers[c][1]+0.45*rng.normal()});
      d.labels.push_back(c);
    }
  for(int i=0;i<n_noise;++i){
    d.points.push_back({rng.uniform(-2.5,6.5), rng.uniform(-2.5,7.5)});
    d.labels.push_back(-1);
  }
  return d;
}

Dataset make_varying_density(int n_each, std::uint64_t seed){
  Rng rng(seed); Dataset d; d.name="varying-density";
  for(int i=0;i<n_each;++i){ // dense: sd 0.15
    d.points.push_back({0.15*rng.normal(), 0.15*rng.normal()});
    d.labels.push_back(0);
  }
  for(int i=0;i<n_each;++i){ // sparse: sd 0.70, centre 1.8 away
    d.points.push_back({1.8+0.70*rng.normal(), 0.70*rng.normal()});
    d.labels.push_back(1);
  }
  return d;
}
} // namespace dbscan
