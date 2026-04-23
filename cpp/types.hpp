#pragma once

#include <bits/stdc++.h>

using Int = __int128_t;

inline std::string int_to_string(Int v) {
  if(v == 0) return "0";
  bool neg = v < 0;
  unsigned __int128 mag = neg ? static_cast<unsigned __int128>(-v) : static_cast<unsigned __int128>(v);
  std::string s;
  while(mag > 0) {
    int digit = static_cast<int>(mag % 10);
    s.push_back(static_cast<char>('0' + digit));
    mag /= 10;
  }
  if(neg) s.push_back('-');
  std::reverse(s.begin(), s.end());
  return s;
}

inline std::ostream& operator<<(std::ostream &os, Int v) {
  os << int_to_string(v);
  return os;
}

inline Int string_to_int(const std::string &s) {
  if(s.empty()) throw std::runtime_error("empty string to string_to_int");
  size_t idx = 0;
  bool neg = false;
  if(s[idx] == '+' || s[idx] == '-') { neg = s[idx] == '-'; idx++; }
  if(idx == s.size()) throw std::runtime_error("invalid integer string");

  constexpr unsigned __int128 umax = ~static_cast<unsigned __int128>(0);
  const Int max_pos = static_cast<Int>(umax >> 1);

  unsigned __int128 mag = 0;
  for(; idx < s.size(); idx++) {
    char c = s[idx];
    if(c < '0' || c > '9') throw std::runtime_error("invalid digit in integer string");
    int digit = c - '0';
    if(mag > (umax / 10)) throw std::overflow_error("Int overflow parsing string");
    mag = mag * 10 + static_cast<unsigned>(digit);
    if(!neg && mag > static_cast<unsigned __int128>(max_pos))
      throw std::overflow_error("Int overflow parsing string");
    if(neg && mag > static_cast<unsigned __int128>(max_pos) + 1)
      throw std::overflow_error("Int overflow parsing string");
  }
  Int val = neg ? -static_cast<Int>(mag) : static_cast<Int>(mag);
  if(neg && val > 0) throw std::overflow_error("Int overflow parsing string");
  if(!neg && val < 0) throw std::overflow_error("Int overflow parsing string");
  return val;
}

inline std::istream& operator>>(std::istream &is, Int &v) {
  std::string token;
  if(!(is >> token)) return is;
  v = string_to_int(token);
  return is;
}

inline Int gcd_int(Int a, Int b) {
  if(a < 0) a = -a;
  if(b < 0) b = -b;
  while(b != 0) {
    Int r = a % b;
    a = b;
    b = r;
  }
  return a;
}

inline Int safe_add(Int a, Int b) {
  Int out;
  if(__builtin_add_overflow(a, b, &out)) throw std::overflow_error("Int overflow on add");
  return out;
}

inline Int safe_sub(Int a, Int b) {
  Int out;
  if(__builtin_sub_overflow(a, b, &out)) throw std::overflow_error("Int overflow on sub");
  return out;
}

inline Int safe_mul(Int a, Int b) {
  Int out;
  if(__builtin_mul_overflow(a, b, &out)) throw std::overflow_error("Int overflow on mul");
  return out;
}

// Fixed-denominator rational.
struct Rat {
  static Int DEN; // set once per test case
  static const Rat BIG;
  Int num{0};     // numerator over common denominator

  Rat() = default;
  explicit Rat(Int whole) { num = safe_mul(whole, DEN); }
  Rat(Int numerator, Int denominator) {
    if(denominator == 0) throw std::runtime_error("denominator not dividing common DEN");
    if(DEN % denominator != 0) throw std::runtime_error("denominator not dividing common DEN");
    num = safe_mul(numerator, DEN / denominator);
  }

  static void set_denominator(Int d) { DEN = d; }

  static Rat from_raw(Int raw_num) {
    Rat r;
    r.num = raw_num;
    return r;
  }

  // Operators
  Rat operator+(const Rat &o) const { Rat r; r.num = safe_add(num, o.num); return r; }
  Rat operator-(const Rat &o) const { Rat r; r.num = safe_sub(num, o.num); return r; }
  Rat operator-() const { Rat r; r.num = -num; return r; }

  Rat& operator+=(const Rat &o) { num = safe_add(num, o.num); return *this; }
  Rat& operator-=(const Rat &o) { num = safe_sub(num, o.num); return *this; }

  Rat operator/(Int d) const {
    if(d == 0) throw std::runtime_error("division by zero");
    if(num % d != 0) throw std::runtime_error("division not integral");
    Rat r; r.num = num / d; return r;
  }

  Rat& operator/=(Int d) {
    if(d == 0) throw std::runtime_error("division by zero");
    if(num % d != 0) throw std::runtime_error("division not integral");
    num /= d;
    return *this;
  }

  Rat operator*(Int k) const { Rat r; r.num = safe_mul(num, k); return r; }

  friend bool operator<(const Rat &a, const Rat &b) { return a.num < b.num; }
  friend bool operator<=(const Rat &a, const Rat &b) { return a.num <= b.num; }
  friend bool operator>(const Rat &a, const Rat &b) { return a.num > b.num; }
  friend bool operator>=(const Rat &a, const Rat &b) { return a.num >= b.num; }
  friend bool operator==(const Rat &a, const Rat &b) { return a.num == b.num; }
  friend bool operator!=(const Rat &a, const Rat &b) { return a.num != b.num; }

  friend std::ostream& operator<<(std::ostream &os, const Rat &r) {
    Int g = gcd_int(r.num, Rat::DEN);
    os << int_to_string(r.num / g) << "/" << int_to_string(Rat::DEN / g);
    return os;
  }
};

inline Int Rat::DEN = 1;
inline const Rat Rat::BIG = []{
  constexpr unsigned __int128 umax = ~static_cast<unsigned __int128>(0);
  const Int max_int = static_cast<Int>(umax >> 1);
  return Rat::from_raw(max_int / 4);
}();

using vInt = std::vector<Int>;
using vRat = std::vector<Rat>;
using vvRat = std::vector<vRat>;
