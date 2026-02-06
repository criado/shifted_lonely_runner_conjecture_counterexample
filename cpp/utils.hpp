#pragma once

#include <bits/stdc++.h>
#include "types.hpp"

// Pretty-print poly[i][j] + poly[j][i] in scientific notation.
inline void print_polytrope_widths(const vvRat &poly, std::ostream &os = std::cout) {
  os << std::scientific << std::setprecision(2);
  const int size = static_cast<int>(poly.size());
  for(int i = 0; i < size; i++) {
    for(int j = 0; j < size; j++) {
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

inline void print_vint(const vInt &v, std::ostream &os = std::cout) {
  for(size_t i = 0; i < v.size(); i++) {
    if(i) os << " ";
    os << v[i];
  }
  os << "\n";
}

inline void print_vrat(const vRat &v, std::ostream &os = std::cout) {
  for(size_t i = 0; i < v.size(); i++) {
    if(i) os << " ";
    os << v[i];
  }
  os << "\n";
}

inline void print_vvrat(const vvRat &m, std::ostream &os = std::cout) {
  for(const auto &row : m) {
    for(size_t j = 0; j < row.size(); j++) {
      if(j) os << " ";
      os << row[j];
    }
    os << "\n";
  }
}
