#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

inline vRat polytrope_center_trop(const vvRat &poly) {
  const int n_local = static_cast<int>(poly.size());
  vRat ans(n_local, Rat(0));
  if(n_local == 0) return ans;

  vRat row_avg(n_local, Rat(0)), col_avg(n_local, Rat(0));
  for(int i = 0; i < n_local; i++) {
    Rat sum_row = Rat(0);
    for(int j = 0; j < n_local; j++) sum_row += poly[i][j];
    row_avg[i] = sum_row / n_local;
  }
  for(int j = 0; j < n_local; j++) {
    Rat sum_col = Rat(0);
    for(int i = 0; i < n_local; i++) sum_col += poly[i][j];
    col_avg[j] = sum_col / n_local;
  }

  vRat cmax(n_local, Rat(0)), cmin(n_local, Rat(0));
  for(int j = 0; j < n_local; j++) {
    Rat mx = poly[0][j] - row_avg[0];
    Rat mn = -poly[j][0] + col_avg[0];
    for(int i = 1; i < n_local; i++) {
      Rat val_max = poly[i][j] - row_avg[i];
      Rat val_min = -poly[j][i] + col_avg[i];
      if(val_max > mx) mx = val_max;
      if(val_min < mn) mn = val_min;
    }
    cmax[j] = mx;
    cmin[j] = mn;
    ans[j] = (cmax[j] + cmin[j]) / 2;
  }

  for(int i = n_local - 1; i >= 0; i--) ans[i] -= ans[0];
  return ans;
}

// Cheap center which is good enough
// The fancy solution would be getting the YTO center.
inline vRat polytrope_center_clas(const vvRat &poly, bool allow_boundary) {
  const int n_local = static_cast<int>(poly.size());
  vRat ans(n_local, Rat(0));
  if(n_local == 0) return ans;

  for(int i = 0; i < n_local; i++) {
    for(int j = 0; j < n_local; j++) {
      ans[j] += poly[i][j];
      ans[j] -= poly[j][i];
    }
  }
  for(int i = 0; i < n_local; i++) ans[i] /= (2 * n_local);
  for(int i = n_local - 1; i >= 0; i--) ans[i] -= ans[0];

  // we no longer need this check anyway.
  //for(int i=0; i<n_local; i++)
    //for(int j=0; j<n_local; j++)
      //assert(i==j || (allow_boundary ? ans[j]-ans[i]<=poly[i][j] : ans[j]-ans[i]<poly[i][j]));
  return ans;
}
