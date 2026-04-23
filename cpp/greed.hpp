#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

enum class KHitKind {
  exterior,
  interior,
  boundary,
};

// kind tells whether x is exterior, interior, or on the boundary of an LR polytrope
// k is the tuple that characterizes the certificate
// x is the current coordinates
struct KHit {
  KHitKind kind{KHitKind::exterior};
  vInt k;
  vRat x;
};

// nullopt means the recursive search found only interior hits.
using SearchResult = std::optional<KHit>;

struct Intervals {
  vRat lendpoint;
  vRat rendpoint;
};

inline Intervals get_intervals(const vInt &v, const vInt &k, const Rat &l) {
  const int n = static_cast<int>(v.size());

#ifdef DEBUG_CHECKS
  assert(k.size() == v.size());
  assert(!v.empty());
  for(int i = 0; i < n; i++) {
    assert(v[i] != 0);
  }
#endif

  Intervals intervals{vRat(n), vRat(n)};
  for(int i = 0; i < n; i++) {
    intervals.lendpoint[i] = (Rat(k[i]) + l) / v[i];
    intervals.rendpoint[i] = (Rat(k[i] + 1) - l) / v[i];
  }

  return intervals;
}

// This returns a struct. It represents the polytrope that covers this x 'most interiorly'
// plus information on whether or not such a polytrope exists
// and if it is a boundary hit or an interior hit.
inline KHit get_k(const vRat &x, const vInt &v, const Rat &l) {
  const int n = static_cast<int>(v.size());

  Rat one(1), zero(0), big= Rat::BIG, gib= -big;

  KHit ans; ans.x = x; // recall that pos_i= 1-x_i*v_i
  vInt k(n);
  Rat bests= -(Rat::from_raw(1)), leftside = gib;
  vRat rightside(n);
  
  // Initialize the intervals and precomp stuff.
  // The invariant is that rightside[i] is the first rightside >=t for each i.
  // and then you go advancing t. we start at t=0. t is implicit.
  vRat period(n), length(n);
  for(int i = 0; i < n; i++) {
    period[i] = Rat(1, v[i]);
    length[i] = (one-l*Int(2))/v[i];

    rightside[i]= x[i] + period[i] - l/v[i];
    while(rightside[i]-period[i]>=zero) {
      k[i]--;
      rightside[i]-=period[i];
    }

    #ifdef DEBUG_CHECKS
    assert(rightside[i]>=zero && rightside[i]-period[i]<zero);
    #endif

    leftside = std::max(leftside, rightside[i]-length[i]);
  }

  while(leftside<=one) {
    int idx_min = 0;
    Rat rs_min = big;

    for(int i=0; i<n; i++) {
      // speed up heuristic
      // we know there is no intersection before leftside so we can skip ahead.
      while(rightside[i]<leftside) {
        rightside[i]+= period[i];
        k[i]+=1;
        // if we successfully enter here, we remove a lot of work.
      }
      leftside= std::max(leftside, rightside[i]-length[i]);
      // end heuristic

      if(rightside[i] < rs_min) {
        rs_min = rightside[i];
        idx_min = i;
      }
    }

    Rat slack = rs_min - leftside;
    if(bests < slack) {
      #ifdef DEBUG_CHECKS
      assert(slack>=zero);
      #endif
      
      bests = slack;
      ans.k = k;
    }

    k[idx_min] += 1;
    rightside[idx_min] += period[idx_min];
    leftside= std::max(leftside, rightside[idx_min]-length[idx_min]);
  }


  if(bests == zero)
    ans.kind = KHitKind::boundary;
  else if(bests > zero)
    ans.kind = KHitKind::interior;

#ifdef DEBUG_CHECKS
  assert(bests>=zero || bests==-Rat::from_raw(1));
  if(ans.kind!=KHitKind::exterior) {
    assert(ans.k.size() == v.size());
    const Intervals intervals = get_intervals(v, ans.k, l);

    bool inclosure=true, ininterior= true;
    for(int i = 0; i < n; i++) {
      for(int j = 0; j < n; j++) {
        if(i == j) continue;
        if(x[j] - x[i] >= intervals.rendpoint[i] - intervals.lendpoint[j])
          ininterior=false;
        if(x[j] - x[i] > intervals.rendpoint[i] - intervals.lendpoint[j])
          inclosure=false;
      }
    }
    if (ans.kind == KHitKind::interior)
      assert(ininterior);
    if (ans.kind == KHitKind::boundary)
      assert(inclosure && !ininterior);
  }
#endif
  
  return ans;
}
