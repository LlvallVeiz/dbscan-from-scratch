#pragma once
#include <cstdint>
#include <cmath>
namespace dbscan {
// Deterministic splitmix64 RNG: same seed -> same datasets on every platform.
class Rng {
 public:
  explicit Rng(std::uint64_t seed): state_(seed) {}
  std::uint64_t next_u64(){
    std::uint64_t z = (state_ += 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
  }
  double uniform(){ // [0,1)
    return (next_u64() >> 11) * (1.0/9007199254740992.0);
  }
  double uniform(double lo, double hi){ return lo + (hi-lo)*uniform(); }
  double normal(){ // Box-Muller, mean 0 sd 1
    if(has_spare_){ has_spare_=false; return spare_; }
    double u1=0.0; do{ u1=uniform(); }while(u1<=1e-12);
    double u2=uniform();
    double r=std::sqrt(-2.0*std::log(u1)), t=2.0*M_PI*u2;
    spare_=r*std::sin(t); has_spare_=true;
    return r*std::cos(t);
  }
 private:
  std::uint64_t state_; bool has_spare_=false; double spare_=0.0;
};
} // namespace dbscan
