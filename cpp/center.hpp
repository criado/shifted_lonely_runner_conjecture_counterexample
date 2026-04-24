#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

template<size_t N>
inline vRat<N> polytrope_center_trop(const vvRat<N> &poly) {
  vRat<N> ans{};
  vRat<N> row_avg{};
  vRat<N> col_avg{};

  for(int i = 0; i < N; i++) {
    Rat sum_row = Rat::zero;
    for(int j = 0; j < N; j++) sum_row += poly[i][j];
    row_avg[i] = sum_row / N;
  }
  for(int j = 0; j < N; j++) {
    Rat sum_col = Rat::zero;
    for(int i = 0; i < N; i++) sum_col += poly[i][j];
    col_avg[j] = sum_col / N;
  }

  vRat<N> cmax{};
  vRat<N> cmin{};
  for(int j = 0; j < N; j++) {
    Rat mx = poly[0][j] - row_avg[0];
    Rat mn = -poly[j][0] + col_avg[0];
    for(int i = 1; i < N; i++) {
      Rat val_max = poly[i][j] - row_avg[i];
      Rat val_min = -poly[j][i] + col_avg[i];
      if(val_max > mx) mx = val_max;
      if(val_min < mn) mn = val_min;
    }
    cmax[j] = mx;
    cmin[j] = mn;
    ans[j] = (cmax[j] + cmin[j]) / 2;
  }

  for(int i = N - 1; i >= 0; i--) ans[i] -= ans[0];
  return ans;
}

// Cheap center which is good enough.
// The fancy solution would be getting the YTO center.
// This assumes shortest paths form.
template<size_t N>
inline vRat<N> polytrope_center_clas(const vvRat<N> &poly) {
  vRat<N> ans{};

  for(int i = 0; i < N; i++) {
    for(int j = 0; j < N; j++) {
      ans[j] += poly[i][j];
      ans[j] -= poly[j][i];
  } }

  for(int i = 0; i < N; i++) ans[i] /= (2 * N);
  for(int i = N - 1; i >= 0; i--) ans[i] -= ans[0];

#ifdef DEBUG_CHECKS
  for(int i=0; i<N; i++)
    for(int j=i+1; j<N; j++)
      if(poly[i][j] + poly[j][i] == Rat::zero)
        assert(ans[j] - ans[i] == poly[i][j]);
      else {
        assert(ans[j] - ans[i] < poly[i][j]);
        assert(ans[i] - ans[j] < poly[j][i]);
      }
#endif

  return ans;
}
