#include "dbscan/dbscan.hpp"
#include <algorithm>
#include <cmath>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace dbscan {

std::vector<int> neighbors_bruteforce(const std::vector<Point>& pts, int i, double eps){
  std::vector<int> out;
  double e2 = eps*eps;
  for(int j=0;j<(int)pts.size();++j)
    if(dist2(pts[i],pts[j]) <= e2) out.push_back(j);
  return out;
}

namespace {
// Uniform grid with cell size = eps: any point within eps of a query point
// lies in the query cell or one of its 8 neighbours, so only those are scanned.
std::vector<std::vector<int>> all_neighbors_grid(const std::vector<Point>& pts, double eps){
  struct KeyHash {
    std::size_t operator()(const long long& k) const noexcept {
      return std::hash<long long>{}(k * 1000003LL);
    }
  };
  auto cell = [&](double v){ return (long long)std::floor(v/eps); };
  // Pack (cx,cy) into one key; coordinates here are far from overflow.
  auto key = [&](long long cx, long long cy){ return (cx+1000000LL)*2000003LL + (cy+1000000LL); };
  std::unordered_map<long long, std::vector<int>, KeyHash> grid;
  for(int i=0;i<(int)pts.size();++i) grid[key(cell(pts[i].x), cell(pts[i].y))].push_back(i);

  std::vector<std::vector<int>> out(pts.size());
  double e2 = eps*eps;
  for(int i=0;i<(int)pts.size();++i){
    long long cx = cell(pts[i].x), cy = cell(pts[i].y);
    for(long long dx=-1;dx<=1;++dx) for(long long dy=-1;dy<=1;++dy){
      auto it = grid.find(key(cx+dx, cy+dy));
      if(it==grid.end()) continue;
      for(int j : it->second)
        if(dist2(pts[i],pts[j]) <= e2) out[i].push_back(j);
    }
    std::sort(out[i].begin(), out[i].end()); // match brute-force order exactly
  }
  return out;
}
} // namespace

std::vector<std::vector<int>> all_neighbors(const std::vector<Point>& pts, double eps,
                                            NeighborMethod method){
  if(eps <= 0.0) throw std::invalid_argument("eps must be > 0");
  if(method==NeighborMethod::Grid) return all_neighbors_grid(pts, eps);
  std::vector<std::vector<int>> out(pts.size());
  for(int i=0;i<(int)pts.size();++i) out[i]=neighbors_bruteforce(pts,i,eps);
  return out;
}

Result run_dbscan(const std::vector<Point>& pts, double eps, int min_pts, NeighborMethod method){
  if(eps <= 0.0) throw std::invalid_argument("eps must be > 0");
  if(min_pts < 1) throw std::invalid_argument("min_pts must be >= 1");
  const int n = (int)pts.size();
  auto nbrs = all_neighbors(pts, eps, method);
  std::vector<char> is_core(n);
  for(int i=0;i<n;++i) is_core[i] = (int)nbrs[i].size() >= min_pts;

  Result r;
  r.labels.assign(n, -1);
  std::vector<char> visited(n, 0);
  int cluster = 0;
  for(int i=0;i<n;++i){
    if(visited[i]) continue;
    visited[i]=1;
    if(!is_core[i]) continue; // tentative noise; may become border later
    // Expand cluster from core point i (breadth-first over core points).
    std::queue<int> q;
    r.labels[i]=cluster; q.push(i);
    while(!q.empty()){
      int p=q.front(); q.pop();
      for(int j : nbrs[p]){
        if(r.labels[j]==-1) r.labels[j]=cluster;   // border or unvisited core
        if(!visited[j]){
          visited[j]=1;
          if(is_core[j]) q.push(j);                 // only core points expand
        }
      }
    }
    ++cluster;
  }
  r.n_clusters = cluster;
  r.types.resize(n);
  for(int i=0;i<n;++i){
    if(is_core[i]){ r.types[i]=PointType::Core; ++r.n_core; }
    else if(r.labels[i]>=0){ r.types[i]=PointType::Border; ++r.n_border; }
    else { r.types[i]=PointType::Noise; ++r.n_noise; }
  }
  return r;
}

} // namespace dbscan
