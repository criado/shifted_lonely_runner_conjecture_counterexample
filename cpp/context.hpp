#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

struct InputContext {
  std::string velocities_file;
  std::string output_file;
  vIntDyn v;
  int n{0};
};

template<size_t N>
struct Intervals {
  vRat<N> left{};
  vRat<N> right{};
};

template<size_t N>
struct Context {
  std::string velocities_file;
  std::string output_file;
  vInt<N> v{};
  vRat<N> period{};
  vRat<N> length{};

  void build_aux(const Rat &l) {
    for(int i = 0; i < N; i++) {
      period[i] = Rat(1, v[i]);
      length[i] = (Rat::one - l * Int(2)) / v[i];
    }
  }

  Intervals<N> get_intervals(const vInt<N> &k, const Rat &l) const {
#ifdef DEBUG_CHECKS
    for(int i = 0; i < N; i++) {
      assert(v[i] != 0);
    }
#endif

    Intervals<N> intervals{};
    for(int i = 0; i < N; i++) {
      intervals.left[i] = Rat(k[i], v[i]) + l / v[i];
      intervals.right[i] = Rat(k[i] + 1, v[i]) - l / v[i];
    }
    return intervals;
  }
};
