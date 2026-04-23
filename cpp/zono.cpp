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
  std::string velocities_file;
  std::string output_file;
  vInt v;
  int n;
};

struct ExteriorPointFound {};

#ifdef STATS
static int depth = 0;
static long long done = 0;
static std::map<int, long long> stats;
static auto start_time = std::chrono::steady_clock::now();

static void print_stats_snapshot(const Context &ctx, const Rat &l) {
  std::cout << "v:";
  for(size_t idx = 0; idx < ctx.v.size(); idx++) {
    std::cout << " " << ctx.v[idx];
  }
  std::cout << "  l=" << l;
  double elapsed = std::chrono::duration_cast<std::chrono::duration<double>>(
      std::chrono::steady_clock::now() - start_time).count();
  std::cout << "  elapsed=" << std::fixed << std::setprecision(2) << elapsed << "s\n";
  print_stats(stats);
  double dps = elapsed > 0 ? static_cast<double>(done) / elapsed : std::numeric_limits<double>::infinity();
  std::cout << " dps=" << std::fixed << std::setprecision(2) << dps << "\n";
  std::cout << std::defaultfloat;
}
#endif

vRat x_to_pos(const vRat &in, const vInt &v) {
  vRat out(in.size());
  Rat zero(0), one(1);
  for(size_t i = 0; i < in.size(); i++) {
    out[i] = Rat(1) - in[i] * v[i];
    if(out[i] == one) out[i] = zero;
  }
  return out;
}

// The main recursive search
// ans is the return object which is passed around. It is an optional<KHit>
// early_return is what allow_boundary used to do but a better name.
// it means that we use open certificate polytropes
// without it, it will use first open certificate polytropes and once a boundary point is found, it will switch to closed certificates.
void rec(const vvRat &poly, const Context &ctx, const Rat &l, SearchResult &ans, bool &early_return) {
  Rat zero(0);

  #ifdef STATS
  depth += 1;
  done += 1;
  stats[depth] += 1;

  if(done % 1000000 == 0) {
    print_stats_snapshot(ctx, l);
  }
  #endif

#ifdef DEBUG_CHECKS
  // test nonemptiness
  for(int i = 0; i < ctx.n; i++) {
    for(int j = 0; j < ctx.n; j++) {
      if(i == j) continue;
      Rat width = poly[i][j] + poly[j][i];
      if(width < zero || (early_return && width<=zero)) {
        assert(false);
        //depth -= 1;
        return;
      }
    }
  }

  // Test shortest paths forem
  for(int k = 0; k < ctx.n; k++)
    for(int i = 0; i < ctx.n; i++)
      for(int j = 0; j < ctx.n; j++)
        if(poly[i][k] + poly[k][j] < poly[i][j])
          throw runtime_error("Not in shortest paths form");
  #endif

  vRat center = polytrope_center_clas(poly);
  KHit hit = get_k(center, ctx.v, l);

  if(hit.kind == KHitKind::exterior) {
    ans = hit;

    #ifdef STATS
    depth -= 1;
    #endif

    throw ExteriorPointFound{};
  }
  else if(hit.kind == KHitKind::boundary) {
    ans = hit;
    early_return=true;
  }

  const Intervals intervals = get_intervals(ctx.v, hit.k, l);
  const auto &lendpoint = intervals.lendpoint;
  const auto &rendpoint = intervals.rendpoint;
  // x[i]+rendpoint[i]>=x[j]+lendpoint[j] =>
  // the certificate is x[j]-x[i]<=rendpoint[i]-lendpoint[j]

  vvRat poly3;
  for(int i = 0; i < ctx.n; i++) {
    for(int j = 0; j < ctx.n; j++) {
      if(i == j) continue;

      if(!early_return && rendpoint[i]-lendpoint[j] >  poly[i][j]) {
        continue;
      }
      if(early_return  && rendpoint[i]-lendpoint[j] >= poly[i][j]) {
        continue;
      }

      // there is a cleaner way to think of the complement. i is the min rendpoint, j is the max lendpoint, and x_i+rendpoint[i]<=x_j+lendpoint[j]. This obviously partitions the complementary except for a measure zero set.

      // hence the conditions of the ij-th cell are
      // x_i-x_j <= lendpoint[j]-rendpoint[i]
      // x_i+rendpoint[i]<=x_t+rendpoint[t]
      // x_j+lendpoint[j]>=x_t+lendpoint[t]
      // For all t. We rephrase them:
      // x_i-x_j <= lendpoint[j]-rendpoint[i]
      // x_i-x_t <= rendpoint[t]-rendpoint[i]
      // x_t-x_j <= lendpoint[j]-lendpoint[t]

      bool empty=false;
      if(early_return) {
        for(int t=0; t<ctx.n; t++) {
          if(t!=i && poly[i][t]+rendpoint[t]-rendpoint[i]<=zero) empty=true;
          if(t!=j && poly[t][j]+lendpoint[j]-lendpoint[t]<=zero) empty=true;
        }
      }
      else {
        for(int t=0; t<ctx.n; t++) {
          if(poly[i][t]+rendpoint[t]-rendpoint[i]<zero) empty=true;
          if(poly[t][j]+lendpoint[j]-lendpoint[t]<zero) empty=true;
        }
      }
      if(empty) continue;

      poly3 = poly;

      poly3[j][i] = std::min(poly3[j][i], lendpoint[j]-rendpoint[i]);

      for(int t = 0; t < ctx.n; t++) {
        if(t != i) poly3[t][i] = std::min(poly3[t][i], rendpoint[t] - rendpoint[i]);
        if(t != j) poly3[j][t] = std::min(poly3[j][t], lendpoint[j] - lendpoint[t]);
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

      empty=false;
      for(int a=0; a<ctx.n; a++)
        for(int b=a+1; b<ctx.n; b++) {
          if(early_return){
            if(poly3[a][b]+poly3[b][a]<=zero)
              empty=true;
          }
          else {
            if(poly3[a][b]+poly3[b][a]<zero)
              empty=true;
          }
        }

      if(!empty) {
#ifdef DEBUG_CHECKS
        for(int a = 0; a < ctx.n; a++)
          for(int b = 0; b < ctx.n; b++)
            if(a != b)
              assert(poly3[a][b] + poly3[b][a] >= zero);
#endif

        rec(poly3, ctx, l, ans, early_return);
      }
    }
  }
  #ifdef STATS
    depth -= 1;
  #endif
}

SearchResult rec_wrapper(Context &ctx, const pair<Int, Int> &l, bool early_return) {
  SearchResult ans = std::nullopt;

  ctx.n = static_cast<int>(ctx.v.size());
  const int n = ctx.n;

  // the denominator is at worst lcm(v)*n*(n+1)*4*l_den
  Int lcm_all = 1;
  for(Int val : ctx.v)
    lcm_all = safe_mul(lcm_all / gcd_int(lcm_all, val), val);

  Int den = safe_mul(lcm_all, Int(n));
  den = safe_mul(den, Int(n + 1));
  den = safe_mul(den, Int(4));
  den = safe_mul(den, l.second);
  Rat::set_denominator(den);

  vvRat poly = get_bounds(ctx.v);

  #ifdef STATS
  depth = 0;
  done = 0;
  stats.clear();
  start_time = std::chrono::steady_clock::now();
  #endif

  try {
    rec(poly, ctx, Rat(l.first, l.second), ans, early_return);
  }
  catch(const ExteriorPointFound &) {
  }

  #ifdef STATS
  print_stats_snapshot(ctx, Rat(l.first, l.second));
  #endif

  return ans;
}

void run_case(Context &ctx) {
  const int n=ctx.n;
  pair<Int,Int> lo(Int(0),Int(1));
  pair<Int,Int> hi(Int(1),Int(2));

  while(true) {
    pair<Int,Int> mid(hi.first+lo.first, hi.second+lo.second);

    // // Uncomment this code if you want just vectors with l<=1/(n+1)
    // // lo >= 1/(n+1) -> too large for me to care
    // if(lo.first * (n+1) >= lo.second)
    //   break;
    // if(mid.first*(n+1) > mid.second) {
    //   hi=mid;
    //   continue;
    // }

    // mid<1/(2n) -> too small
    if(mid.first*2*n<mid.second) {
      lo = mid;
      continue;
    }

    SearchResult ans = rec_wrapper(ctx, mid, false);
    if(ans && ans->kind == KHitKind::boundary) {
      std::ofstream fout(ctx.output_file, std::ios::app);
      if(!fout) throw std::runtime_error("Failed to open output file: " + ctx.output_file);

      print_vint(ctx.v, fout);
      print_vrat(x_to_pos(ans->x, ctx.v), fout);
      fout << mid.first << "/" << mid.second << "\n";
      return;
    }
    else if(!ans) lo=mid;
    else hi=mid;
  }
}

int main(int argc, char **argv) {
  Context ctx;
  if(argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>\n";
    return 1;
  }
  ctx.velocities_file = argv[1];
  ctx.output_file = argv[2];

  std::ifstream fin(ctx.velocities_file);
  if(!fin) {
    std::cerr << "Failed to open " << ctx.velocities_file << "\n";
    return 1;
  }

  std::string line_v;
  while(std::getline(fin, line_v)) {
    std::istringstream iss(line_v);
    ctx.v.clear();
    Int val = 0;
    while(iss >> val) {
      ctx.v.push_back(val);
    }
    if(ctx.v.empty()) continue;
    ctx.n= ctx.v.size();
    run_case(ctx);
  }

  return 0;
}
