#pragma once

#include <bits/stdc++.h>
#include "context.hpp"
#include "types.hpp"

enum class KHitKind {
  exterior,
  interior,
  boundary,
};

template<size_t N>
struct KHit {
  KHitKind kind{KHitKind::exterior};
  vInt<N> k{};
  vRat<N> x{};
};

template<size_t N>
using SearchResult = std::optional<KHit<N>>;

template<size_t N>
inline KHit<N> get_k(const vRat<N> &x, const Context<N> &ctx, const Rat &l) {
  const Rat gib = -Rat::big;

  KHit<N> ans;
  ans.x = x;
  vInt<N> k{};
  Rat bests = -Rat::eps;
  Rat leftside = gib;
  vRat<N> rightside{};
  
  for(int i = 0; i < N; i++) {
    rightside[i] = x[i] + ctx.period[i] - l / ctx.v[i];
    while(rightside[i] - ctx.period[i] >= Rat::zero) {
      k[i]--;
      rightside[i] -= ctx.period[i];
    }

#ifdef DEBUG_CHECKS
    assert(rightside[i] >= Rat::zero && rightside[i] - ctx.period[i] < Rat::zero);
#endif

    leftside = std::max(leftside, rightside[i] - ctx.length[i]);
  }

  while(leftside <= Rat::one) {
    int idx_min = 0;
    Rat rs_min = Rat::big;

    for(int i = 0; i < N; i++) {
      while(rightside[i] < leftside) {
        rightside[i] += ctx.period[i];
        k[i] += 1;
      }
      leftside = std::max(leftside, rightside[i] - ctx.length[i]);

      if(rightside[i] < rs_min) {
        rs_min = rightside[i];
        idx_min = i;
      }
    }

    Rat slack = rs_min - leftside;
    if(bests < slack) {
#ifdef DEBUG_CHECKS
      assert(slack >= Rat::zero);
#endif
      bests = slack;
      ans.k = k;
    }

    k[idx_min] += 1;
    rightside[idx_min] += ctx.period[idx_min];
    leftside = std::max(leftside, rightside[idx_min] - ctx.length[idx_min]);
  }

  if(bests == Rat::zero)
    ans.kind = KHitKind::boundary;
  else if(bests > Rat::zero)
    ans.kind = KHitKind::interior;

#ifdef DEBUG_CHECKS
  assert(bests >= Rat::zero || bests == -Rat::eps);
  if(ans.kind != KHitKind::exterior) {
    const Intervals<N> intervals = ctx.get_intervals(ans.k, l);

    bool inclosure = true;
    bool ininterior = true;
    for(int i = 0; i < N; i++) {
      for(int j = 0; j < N; j++) {
        if(i == j) continue;
        if(x[j] - x[i] >= intervals.right[i] - intervals.left[j])
          ininterior = false;
        if(x[j] - x[i] > intervals.right[i] - intervals.left[j])
          inclosure = false;
      }
    }
    if(ans.kind == KHitKind::interior)
      assert(ininterior);
    if(ans.kind == KHitKind::boundary)
      assert(inclosure && !ininterior);
  }
#endif
  
  return ans;
}
