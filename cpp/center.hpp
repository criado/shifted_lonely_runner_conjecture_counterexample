#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

inline vRat polytrope_center_trop(const vvRat &poly) {
  const int n = static_cast<int>(poly.size());
  vRat ans(n, Rat(0));
  if(n == 0) return ans;

  vRat row_avg(n, Rat(0)), col_avg(n, Rat(0));
  for(int i = 0; i < n; i++) {
    Rat sum_row = Rat(0);
    for(int j = 0; j < n; j++) sum_row += poly[i][j];
    row_avg[i] = sum_row / n;
  }
  for(int j = 0; j < n; j++) {
    Rat sum_col = Rat(0);
    for(int i = 0; i < n; i++) sum_col += poly[i][j];
    col_avg[j] = sum_col / n;
  }

  vRat cmax(n, Rat(0)), cmin(n, Rat(0));
  for(int j = 0; j < n; j++) {
    Rat mx = poly[0][j] - row_avg[0];
    Rat mn = -poly[j][0] + col_avg[0];
    for(int i = 1; i < n; i++) {
      Rat val_max = poly[i][j] - row_avg[i];
      Rat val_min = -poly[j][i] + col_avg[i];
      if(val_max > mx) mx = val_max;
      if(val_min < mn) mn = val_min;
    }
    cmax[j] = mx;
    cmin[j] = mn;
    ans[j] = (cmax[j] + cmin[j]) / 2;
  }

  for(int i = n - 1; i >= 0; i--) ans[i] -= ans[0];
  return ans;
}

// Cheap center which is good enough.
// The fancy solution would be getting the YTO center.
// This assumes shortest paths form.
inline vRat polytrope_center_clas(const vvRat &poly) {
  const int n = static_cast<int>(poly.size());
  vRat ans(n, Rat(0));
  if(n == 0) return ans;

  for(int i = 0; i < n; i++) {
    for(int j = 0; j < n; j++) {
      ans[j] += poly[i][j];
      ans[j] -= poly[j][i];
  } }

  for(int i = 0; i < n; i++) ans[i] /= (2 * n);
  for(int i = n - 1; i >= 0; i--) ans[i] -= ans[0];

#ifdef DEBUG_CHECKS
  // We should not need this check anyway.
  for(int i=0; i<n; i++)
    for(int j=i+1; j<n; j++)
      if(poly[i][j] + poly[j][i] == Rat(0))
        assert(ans[j] - ans[i] == poly[i][j]);
      else {
        assert(ans[j] - ans[i] < poly[i][j]);
        assert(ans[i] - ans[j] < poly[j][i]);
      }
#endif

  return ans;
}
