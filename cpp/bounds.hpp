#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

// This gets you a starting polytrope
vvRat get_bounds(const vInt &v){
  int n= v.size();
  vvRat ans(n, vRat(n, Rat::BIG));

  // This is the less fancy domain that I can prove
  for(int i=1; i<n; i++) {
    ans[0][i]=Rat(1,v[i]);
    ans[i][0]=Rat(0);
  }
  ans[0][1]= Rat(1, safe_mul(v[0]/gcd_int(v[0],v[1]),v[1]));

  // // this is the fancier boundary we hint at in the paper
  // // But unfortunately I'm not an algebra guy so I couldn't prove it. Therefore it remains commented

  // int mini=1;
  // Int firstentry= v[0];

  // for(int i=1; i<n; i++) {
  //   Int g = gcd_int(firstentry, v[i]);
  //   Int denom = safe_mul(v[i], firstentry / g);
  //   ans[0][i]=Rat(1, denom);
  //   ans[i][0]=Rat(0);

  //   if(ans[0][i]<ans[0][mini]) mini=i;
  //   firstentry=g;
  // }

  // // ans[0][mini]/=2; // time mirror symmetry

  for(int i=0; i<n; i++)
    ans[i][i]=Rat(0);

  // a Ford Fulkerson run to make the polytrope tight
  for(int k=0; k<n; k++) {
    for(int i=0; i<n; i++) {
      for(int j=0; j<n; j++) {
        ans[i][j]=std::min(ans[i][j],ans[i][k]+ans[k][j]);
  } } }

  return ans;
}
