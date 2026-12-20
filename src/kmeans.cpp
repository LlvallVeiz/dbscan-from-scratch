#include "dbscan/kmeans.hpp"
#include "dbscan/rng.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
namespace dbscan {
std::vector<int> kmeans_lite(const std::vector<Point>& pts, int k, std::uint64_t seed, int max_iter){
  if(k<1 || k>(int)pts.size()) throw std::invalid_argument("kmeans: bad k");
  Rng rng(seed);
  std::vector<int> idx(pts.size());
  for(int i=0;i<(int)pts.size();++i) idx[i]=i;
  for(int i=(int)idx.size()-1;i>0;--i){ // Fisher-Yates with our RNG
    int j=(int)(rng.uniform()*(i+1)); std::swap(idx[i],idx[j]);
  }
  std::vector<Point> cent(k);
  for(int c=0;c<k;++c) cent[c]=pts[idx[c]];
  std::vector<int> labels(pts.size(),0);
  for(int iter=0;iter<max_iter;++iter){
    bool changed=false;
    for(int i=0;i<(int)pts.size();++i){
      int best=0; double bd=std::numeric_limits<double>::infinity();
      for(int c=0;c<k;++c){ double dd=dist2(pts[i],cent[c]); if(dd<bd){bd=dd;best=c;} }
      if(labels[i]!=best){ labels[i]=best; changed=true; }
    }
    std::vector<Point> sum(k); std::vector<int> cnt(k,0);
    for(int i=0;i<(int)pts.size();++i){ sum[labels[i]].x+=pts[i].x; sum[labels[i]].y+=pts[i].y; ++cnt[labels[i]]; }
    for(int c=0;c<k;++c) if(cnt[c]) cent[c]={sum[c].x/cnt[c], sum[c].y/cnt[c]};
    if(!changed) break;
  }
  return labels;
}
} // namespace dbscan
