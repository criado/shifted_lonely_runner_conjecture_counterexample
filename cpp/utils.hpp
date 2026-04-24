#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

template<size_t N>
inline void print_polytrope_widths(const vvRat<N> &poly, std::ostream &os = std::cout) {
  os << std::scientific << std::setprecision(2);
  for(int i = 0; i < N; i++) {
    for(int j = 0; j < N; j++) {
      const Rat width = poly[i][j] + poly[j][i];
      long double as_double = static_cast<long double>(width.num) / static_cast<long double>(Rat::DEN);
      os << std::setw(12) << as_double << " ";
    }
    os << "\n";
  }
  os << std::defaultfloat;
}

inline void print_stats(const std::map<int, long long> &stats, std::ostream &os = std::cout) {
  os << "{";
  bool first = true;
  for(const auto &kv : stats) {
    if(!first) os << ", ";
    os << kv.first << ":" << kv.second;
    first = false;
  }
  os << "}";
}

inline void print_vint(const vIntDyn &v, std::ostream &os = std::cout) {
  for(size_t i = 0; i < v.size(); i++) {
    if(i) os << " ";
    os << v[i];
  }
  os << "\n";
}

template<size_t N>
inline void print_vint(const vInt<N> &v, std::ostream &os = std::cout) {
  for(int i = 0; i < N; i++) {
    if(i) os << " ";
    os << v[i];
  }
  os << "\n";
}

template<size_t N>
inline void print_vrat(const vRat<N> &v, std::ostream &os = std::cout) {
  for(int i = 0; i < N; i++) {
    if(i) os << " ";
    os << v[i];
  }
  os << "\n";
}

template<size_t N>
inline void print_vvrat(const vvRat<N> &m, std::ostream &os = std::cout) {
  for(const auto &row : m) {
    for(int j = 0; j < N; j++) {
      if(j) os << " ";
      os << row[j];
    }
    os << "\n";
  }
}
