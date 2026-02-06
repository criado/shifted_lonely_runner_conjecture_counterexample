#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

inline Rat left_interval_side(const vRat &x, int i, const vInt &k, const vInt &v, const Rat &l) {
  return Rat(k[i]) / v[i] + l / v[i] + x[i];
}

inline Rat right_interval_side(const vRat &x, int i, const vInt &k, const vInt &v, const Rat &l) {
  return Rat(k[i] + 1) / v[i] - l / v[i] + x[i];
}

inline vInt get_k(const vRat &x, const vInt &v, const Rat &l, bool allow_boundary) {
  const int n = static_cast<int>(v.size());

  vInt k(n), bestk;
  Rat bests = Rat(-1);

  // Precompute reciprocals and l/v terms to avoid repeated divisions.
  vRat inv_v(n), l_over_v(n);
  for(int i = 0; i < n; i++) {
    inv_v[i] = Rat(1, v[i]);
    l_over_v[i] = l / v[i];
  }

  Rat leftside = -BIG;
  vRat rightside(n);

  for(int i = 0; i < n; i++) {
    Rat left_i = inv_v[i] * k[i] + l_over_v[i] + x[i];
    if(left_i > leftside) leftside = left_i;
    rightside[i] = inv_v[i] * (k[i] + 1) - l_over_v[i] + x[i];
  }

  Rat start = rightside[0];
  for(int i = 1; i < n; i++) if(rightside[i] < start) start = rightside[i];
  if(start < leftside) start = leftside;

  while(leftside<=start+Rat(1)) {
    // Find current minimum rightside and its family (n is small).
    int family = 0;
    Rat rs_min = rightside[0];
    for(int i = 1; i < n; i++) {
      if(rightside[i] < rs_min) {
        rs_min = rightside[i];
        family = i;
      }
    }

    Rat slack = rs_min - leftside;
    if(Rat(0)<=slack && bests < slack) {
      bests = slack;
      bestk = k;
    }

    k[family] += 1;

    Rat new_left = inv_v[family] * k[family] + l_over_v[family] + x[family];
    if(new_left > leftside) leftside = new_left;
    rightside[family] = inv_v[family] * (k[family] + 1) - l_over_v[family] + x[family];
  }

  if (bests==Rat(-1) || (allow_boundary && bests==Rat(0)))
    return vInt();

  return bestk;
}
