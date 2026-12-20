#include "dbscan/metrics.hpp"
#include "dbscan/point.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>

namespace dbscan {
namespace { double choose2(double n){ return n*(n-1.0)/2.0; } }

double adjusted_rand_index(const std::vector<int>& truth, const std::vector<int>& pred){
  if(truth.size()!=pred.size()) throw std::invalid_argument("ARI: size mismatch");
  const double n = (double)truth.size();
  if(n < 2) return 1.0;
  std::map<std::pair<int,int>, double> table;
  std::map<int,double> row, col;
  for(std::size_t i=0;i<truth.size();++i){
    table[{truth[i],pred[i]}] += 1.0;
    row[truth[i]] += 1.0; col[pred[i]] += 1.0;
  }
  double sum_ij=0, sum_row=0, sum_col=0;
  for(auto& kv : table) sum_ij += choose2(kv.second);
  for(auto& kv : row)   sum_row += choose2(kv.second);
  for(auto& kv : col)   sum_col += choose2(kv.second);
  double expected = sum_row*sum_col/choose2(n);
  double max_index = 0.5*(sum_row+sum_col);
  if(max_index==expected) return 1.0; // both are a single cluster / all singletons
  return (sum_ij-expected)/(max_index-expected);
}

double silhouette(const std::vector<Point>& pts, const std::vector<int>& labels){
  std::map<int, std::vector<int>> clusters;
  for(int i=0;i<(int)pts.size();++i)
    if(labels[i]>=0) clusters[labels[i]].push_back(i);
  if(clusters.size()<2) return std::numeric_limits<double>::quiet_NaN();
  double total=0.0; int counted=0;
  for(auto& kv : clusters){
    const auto& members = kv.second;
    for(int i : members){
      if(members.size()==1){ ++counted; continue; } // s(i)=0 by convention
      double a=0.0;
      for(int j : members) if(j!=i) a += dist(pts[i],pts[j]);
      a /= (double)(members.size()-1);
      double b=std::numeric_limits<double>::infinity();
      for(auto& other : clusters){
        if(other.first==kv.first) continue;
        double m=0.0;
        for(int j : other.second) m += dist(pts[i],pts[j]);
        m /= (double)other.second.size();
        b = std::min(b,m);
      }
      double denom = std::max(a,b);
      total += (denom>0.0 ? (b-a)/denom : 0.0);
      ++counted;
    }
  }
  return counted ? total/counted : std::numeric_limits<double>::quiet_NaN();
}
} // namespace dbscan
