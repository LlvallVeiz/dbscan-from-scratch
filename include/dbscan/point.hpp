#pragma once
#include <cmath>
namespace dbscan {
struct Point { double x=0.0, y=0.0; };
inline double dist2(const Point& a, const Point& b){
  double dx=a.x-b.x, dy=a.y-b.y; return dx*dx+dy*dy;
}
inline double dist(const Point& a, const Point& b){ return std::sqrt(dist2(a,b)); }
} // namespace dbscan
