#include <bits/stdc++.h>
#include <chrono>
#include <fstream>
#include <sstream>
#include "types.hpp"
#include "center.hpp"
#include "greed.hpp"
#include "utils.hpp"
#include "bounds.hpp"

using namespace std;

struct Context {
  vInt v;
  int n;
  Rat l;
  bool allow_boundary;
};

struct Config {
  // allow_boundary: if true, loneliness certificates are open sets (strong SLRC setting).
  // This means the point is allowed to lie on the boundary of a certificate, i.e. we
  // certify gamma(v) <= gamma rather than gamma(v) < gamma.
  bool allow_boundary{false};
  bool has_l_override{false};
  Int l_num{1};
  Int l_den{1};
  std::string velocities_file{"velocities_5_.txt"};
};

// Parses "--l<num/den" or "--l<=num/den". Sets cfg.allow_boundary and l fields.
// Returns false on parse error.
static bool parse_l_flag(const std::string &flag, Config &cfg) {
  // Determine prefix: "--l<=" or "--l<"
  bool leq = false;
  size_t frac_start = 0;
  if(flag.rfind("--l<=", 0) == 0) {
    leq = true;
    frac_start = 5;
  } else if(flag.rfind("--l<", 0) == 0) {
    leq = false;
    frac_start = 4;
  } else {
    return false;
  }
  std::string frac = flag.substr(frac_start);
  size_t slash = frac.find('/');
  if(slash == std::string::npos || slash == 0 || slash + 1 == frac.size()) return false;
  std::string num_s = frac.substr(0, slash);
  std::string den_s = frac.substr(slash + 1);
  cfg.allow_boundary = leq;
  cfg.has_l_override = true;
  cfg.l_num = string_to_int(num_s);
  cfg.l_den = string_to_int(den_s);
  return true;
}

static int depth = 0;
static long long done = 0;
static std::map<int, long long> stats;
static auto start_time = std::chrono::steady_clock::now();
static bool skip_case = false;

static bool is_int_string(const std::string &s) {
  if(s.empty()) return false;
  size_t idx = 0;
  if(s[idx] == '+' || s[idx] == '-') idx++;
  if(idx == s.size()) return false;
  for(; idx < s.size(); idx++) {
    if(s[idx] < '0' || s[idx] > '9') return false;
  }
  return true;
}

vRat x_to_pos(const vRat &in, const vInt &v) {
  vRat out(in.size());
  for(size_t i = 0; i < in.size(); i++) {
    out[i] = Rat(1) - in[i] * v[i];
  }
  return out;
}

void rec(const vvRat &poly, const Context &ctx) {
  if(skip_case) return;
  depth += 1;
  done += 1;
  stats[depth] += 1;

  assert(depth<100);

  if (done % 100000 == 0) {
    std::cout << "v:";
    for(size_t idx = 0; idx < ctx.v.size(); idx++) {
      std::cout << (idx ? " " : " ") << ctx.v[idx];
    }
    double elapsed = std::chrono::duration_cast<std::chrono::duration<double>>(std::chrono::steady_clock::now() - start_time).count();
    std::cout << "  elapsed=" << std::fixed << std::setprecision(2) << elapsed << "s\n";
    print_stats(stats);
    double dps = elapsed > 0 ? static_cast<double>(done) / elapsed : std::numeric_limits<double>::infinity();
    cout << " dps=" << std::fixed << std::setprecision(2) << dps << "\n";
    cout << std::defaultfloat;
  }

  for(int i = 0; i < ctx.n; i++) {
    for(int j = 0; j < ctx.n; j++) {
      if(i == j) continue;
      Rat width = poly[i][j] + poly[j][i];
      if(ctx.allow_boundary) {
        if(width < Rat(0)) { depth -= 1; return; }
      } else {
        if(width <= Rat(0)) { depth -= 1; return; }
      }
    }
  }

  for(int k = 0; k < ctx.n; k++)
    for(int i = 0; i < ctx.n; i++)
      for(int j = 0; j < ctx.n; j++)
        if(poly[i][k] + poly[k][j] < poly[i][j])
          throw runtime_error("Not in shortest paths form");

  vRat center = polytrope_center_clas(poly, ctx.allow_boundary);
  vInt ks = get_k(center, ctx.v, ctx.l, ctx.allow_boundary);

  if(ks.empty()) {
    std::ofstream fout("solutions_found.txt", std::ios::app);
    if(!fout) {
      std::cerr << "Failed to open solutions_found.txt for writing\n";
    } else {
      print_vint(ctx.v, fout);
      vRat pos = x_to_pos(center, ctx.v);
      print_vrat(pos, fout);
    }
    skip_case = true;
    depth -= 1;
    return;
  }

  vvRat poly2(ctx.n, vRat(ctx.n, Rat(0)));
  for(int i = 0; i < ctx.n; i++) {
    for(int j = 0; j < ctx.n; j++) {
      if(i == j) continue;
      poly2[i][j] = Rat(ks[i] + 1) / ctx.v[i] - ctx.l / ctx.v[i] - Rat(ks[j]) / ctx.v[j] - ctx.l / ctx.v[j];
    }
  }


  /*
  for(int i = 0; i < ctx.n; i++) {
    for(int j = 0; j < ctx.n; j++) {
      if(i == j) continue;
      const bool inside = ctx.allow_boundary ? (center[j] - center[i] <= poly2[i][j])
                                             : (center[j] - center[i] <  poly2[i][j]);
      if(!inside) {
        std::cerr << "center not interior\n";
        std::cerr << "velocity: ";
        print_vint(ctx.v, std::cerr);
        std::cerr << "center: ";
        print_vrat(center, std::cerr);
        std::cerr << "polytrope:\n";
        print_vvrat(poly2, std::cerr);
        throw runtime_error("center not interior");
  } } }
  */

  for(int i = 0; i < ctx.n; i++) {
    for(int j = 0; j < ctx.n; j++) {
      if(i == j) continue;
      if(ctx.allow_boundary && poly2[i][j] > poly[i][j]) continue;
      if(!ctx.allow_boundary && poly2[i][j] >= poly[i][j]) continue;

      vvRat poly3 = poly;

      poly3[j][i] = std::min(poly3[j][i], -poly2[i][j]);

      for(int t = 0; t < ctx.n; t++) {
        if(t != i) poly3[t][i] = std::min(poly3[t][i], poly2[t][j] - poly2[i][j]);
      }
      for(int t = 0; t < ctx.n; t++) {
        if(t != j) poly3[j][t] = std::min(poly3[j][t], poly2[i][t] - poly2[i][j]);
      }

      for(int a = 0; a < ctx.n; a++)
        for(int b = 0; b < ctx.n; b++)
          poly3[a][i] = std::min(poly3[a][i], poly3[a][b] + poly3[b][i]);
      for(int a = 0; a < ctx.n; a++)
        for(int b = 0; b < ctx.n; b++)
          poly3[a][b] = std::min(poly3[a][b], poly3[a][i] + poly3[i][b]);
      for(int a = 0; a < ctx.n; a++)
        for(int b = 0; b < ctx.n; b++)
          poly3[j][a] = std::min(poly3[j][a], poly3[b][a] + poly3[j][b]);
      for(int a = 0; a < ctx.n; a++)
        for(int b = 0; b < ctx.n; b++)
          poly3[a][b] = std::min(poly3[a][b], poly3[a][j] + poly3[j][b]);

      rec(poly3, ctx);
    }
  }
  depth -= 1;
}

vInt parse_int_line(const std::string &line) {
  std::istringstream iss(line);
  vInt out;
  Int val;
  while(iss >> val) {
    out.push_back(val);
  }
  return out;
}

void run_case(const vInt &v, const Config &cfg) {
  const int n = static_cast<int>(v.size());

  // Build common denominator: lcm(v) * n * (n+1) * 4 * l_den (if overridden)
  Int lcm_all = 1;
  for(Int val : v) {
    Int g = gcd_int(lcm_all, val);
    lcm_all = safe_mul(lcm_all / g, val);
  }
  Int l_den_case = cfg.has_l_override ? cfg.l_den : Int(n + 1);

  Int den = safe_mul(lcm_all, Int(n));
  den = safe_mul(den, Int(n + 1));
  den = safe_mul(den, Int(4));
  den = safe_mul(den, l_den_case);
  Rat::set_denominator(den);

  // set BIG to a large positive number in raw numerator units
  unsigned __int128 umax = ~static_cast<unsigned __int128>(0);
  Int max_int = static_cast<Int>(umax >> 1);
  BIG = Rat::from_raw(max_int / 4);

  Context ctx{
    v,
    n,
    cfg.has_l_override ? Rat(cfg.l_num, cfg.l_den) : Rat(1, n+1),
    cfg.allow_boundary
  };
  vvRat poly=get_bounds(v);

  depth = 0;
  done = 0;
  stats.clear();
  start_time = std::chrono::steady_clock::now();
  skip_case = false;
  rec(poly, ctx);
}

int main(int argc, char **argv) {
  if(argc < 4 || argc > 5) {
    std::cerr << "Usage: " << argv[0] << " <file> <a> <b> [--l<lnum/lden|--l<=lnum/lden]\n";
    return 1;
  }

  Config cfg;
  int idx = 1;
  cfg.velocities_file = argv[idx++];

  if(idx + 1 >= argc) {
    std::cerr << "Usage: " << argv[0] << " <file> <a> <b> [--l<lnum/lden|--l<=lnum/lden]\n";
    return 1;
  }
  if(!is_int_string(argv[idx]) || !is_int_string(argv[idx + 1])) {
    std::cerr << "Expected integers for <a> <b>.\n";
    return 1;
  }
  int a = std::stoi(argv[idx++]);
  int b = std::stoi(argv[idx++]);
  if(b <= 0 || a < 0 || a >= b) {
    std::cerr << "Require 0 <= a < b and b > 0.\n";
    return 1;
  }

  if(idx < argc) {
    std::string lflag = argv[idx++];
    if(!parse_l_flag(lflag, cfg)) {
      std::cerr << "Expected l flag as --l<lnum/lden or --l<=lnum/lden\n";
      return 1;
    }
  }

  if(idx != argc) {
    std::cerr << "Unexpected extra arguments.\n";
    return 1;
  }

  std::ifstream fin(cfg.velocities_file);
  if(!fin) {
    std::cerr << "Failed to open " << cfg.velocities_file << "\n";
    return 1;
  }

  std::string line_v;
  int case_idx = 0;
  while(std::getline(fin, line_v)) {
    if(case_idx % b == a) {
      vInt v = parse_int_line(line_v);
      run_case(v, cfg);
    }
    case_idx++;
  }

  return 0;
}
