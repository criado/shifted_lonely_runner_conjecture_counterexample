#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

template<size_t N>
vvRat<N> get_bounds(const vInt<N> &v){
  vvRat<N> ans{};
  for(int i = 0; i < N; i++)
    for(int j = 0; j < N; j++)
      ans[i][j] = Rat::big;

  for(int i = 1; i < N; i++) {
    ans[0][i] = Rat(1, v[i]);
    ans[i][0] = Rat::zero;
  }
  if constexpr (N > 1) {
    ans[0][1] = Rat(1, safe_mul(v[0] / gcd_int(v[0], v[1]), v[1]));
  }

  for(int i = 0; i < N; i++)
    ans[i][i] = Rat::zero;

  for(int k = 0; k < N; k++) {
    for(int i = 0; i < N; i++) {
      for(int j = 0; j < N; j++) {
        ans[i][j] = std::min(ans[i][j], ans[i][k] + ans[k][j]);
  } } }

  return ans;
}
