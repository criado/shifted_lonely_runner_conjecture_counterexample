#include <bits/stdc++.h>
#include <chrono>
#include <fstream>
#include <sstream>
#include "types.hpp"
#include "context.hpp"
#include "center.hpp"
#include "greed.hpp"
#include "utils.hpp"
#include "bounds.hpp"

using namespace std;

namespace {

constexpr size_t MAX_TEMPLATE_N = 30;

struct ExteriorPointFound {};

#ifdef STATS
static int depth = 0;
static long long done = 0;
static std::map<int, long long> stats;
static auto start_time = std::chrono::steady_clock::now();

template<size_t N>
static void print_stats_snapshot(const Context<N> &ctx, const Rat &l) {
  std::cout << "v:";
  for(int idx = 0; idx < N; idx++) {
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

template<size_t N>
vRat<N> x_to_pos(const vRat<N> &in, const vInt<N> &v) {
  vRat<N> out{};
  for(int i = 0; i < N; i++) {
    out[i] = Rat::one - in[i] * v[i];
    if(out[i] == Rat::one) out[i] = Rat::zero;
  }
  return out;
}

template<size_t N>
void rec(const vvRat<N> &poly, Context<N> &ctx, const Rat &l, SearchResult<N> &ans, bool &early_return) {
#ifdef STATS
  depth += 1;
  done += 1;
  stats[depth] += 1;

  if(done % 1000000 == 0) {
    print_stats_snapshot(ctx, l);
  }
#endif

#ifdef DEBUG_CHECKS
  for(int i = 0; i < N; i++) {
    for(int j = 0; j < N; j++) {
      if(i == j) continue;
      Rat width = poly[i][j] + poly[j][i];
      if(width < Rat::zero || (early_return && width <= Rat::zero)) {
        assert(false);
        return;
      }
    }
  }

  for(int k = 0; k < N; k++)
    for(int i = 0; i < N; i++)
      for(int j = 0; j < N; j++)
        if(poly[i][k] + poly[k][j] < poly[i][j])
          throw runtime_error("Not in shortest paths form");
#endif

  vRat<N> center = polytrope_center_clas(poly);
  KHit<N> hit = get_k(center, ctx, l);

  if(hit.kind == KHitKind::exterior) {
    ans = hit;

#ifdef STATS
    depth -= 1;
#endif

    throw ExteriorPointFound{};
  } else if(hit.kind == KHitKind::boundary) {
    ans = hit;
    early_return = true;
  }

  const Intervals<N> intervals = ctx.get_intervals(hit.k, l);
  const auto &left = intervals.left;
  const auto &right = intervals.right;

  vvRat<N> poly3{};
  for(int i = 0; i < N; i++) {
    for(int j = 0; j < N; j++) {
      if(i == j) continue;

      if(!early_return && right[i] - left[j] > poly[i][j]) {
        continue;
      }
      if(early_return && right[i] - left[j] >= poly[i][j]) {
        continue;
      }

      bool empty = false;
      if(early_return) {
        for(int t = 0; t < N; t++) {
          if(t != i && poly[i][t] + right[t] - right[i] <= Rat::zero) empty = true;
          if(t != j && poly[t][j] + left[j] - left[t] <= Rat::zero) empty = true;
        }
      } else {
        for(int t = 0; t < N; t++) {
          if(poly[i][t] + right[t] - right[i] < Rat::zero) empty = true;
          if(poly[t][j] + left[j] - left[t] < Rat::zero) empty = true;
        }
      }
      if(empty) continue;

      poly3 = poly;

      poly3[j][i] = std::min(poly3[j][i], left[j] - right[i]);

      for(int t = 0; t < N; t++) {
        if(t != i) poly3[t][i] = std::min(poly3[t][i], right[t] - right[i]);
        if(t != j) poly3[j][t] = std::min(poly3[j][t], left[j] - left[t]);
      }

      for(int a = 0; a < N; a++)
        for(int b = 0; b < N; b++)
          poly3[a][i] = std::min(poly3[a][i], poly3[a][b] + poly3[b][i]);
      for(int a = 0; a < N; a++)
        for(int b = 0; b < N; b++)
          poly3[a][b] = std::min(poly3[a][b], poly3[a][i] + poly3[i][b]);
      for(int a = 0; a < N; a++)
        for(int b = 0; b < N; b++)
          poly3[j][a] = std::min(poly3[j][a], poly3[b][a] + poly3[j][b]);
      for(int a = 0; a < N; a++)
        for(int b = 0; b < N; b++)
          poly3[a][b] = std::min(poly3[a][b], poly3[a][j] + poly3[j][b]);

      empty = false;
      for(int a = 0; a < N; a++) {
        for(int b = a + 1; b < N; b++) {
          if(early_return) {
            if(poly3[a][b] + poly3[b][a] <= Rat::zero)
              empty = true;
          } else {
            if(poly3[a][b] + poly3[b][a] < Rat::zero)
              empty = true;
          }
        }
      }

      if(!empty) {
#ifdef DEBUG_CHECKS
        for(int a = 0; a < N; a++)
          for(int b = 0; b < N; b++)
            if(a != b)
              assert(poly3[a][b] + poly3[b][a] >= Rat::zero);
#endif

        rec(poly3, ctx, l, ans, early_return);
      }
    }
  }

#ifdef STATS
  depth -= 1;
#endif
}

template<size_t N>
SearchResult<N> rec_wrapper(Context<N> &ctx, const pair<Int, Int> &l, bool early_return) {
  SearchResult<N> ans = std::nullopt;

  Int lcm_all = 1;
  for(Int val : ctx.v)
    lcm_all = safe_mul(lcm_all / gcd_int(lcm_all, val), val);

  Int den = safe_mul(lcm_all, Int(N));
  den = safe_mul(den, Int(N + 1));
  den = safe_mul(den, Int(4));
  den = safe_mul(den, l.second);
  (void)checked_mul(den, Int(2));
  Rat::set_denominator(den);
  const Rat rat_l(l.first, l.second);
  ctx.build_aux(rat_l);

  vvRat<N> poly = get_bounds(ctx.v);

#ifdef STATS
  depth = 0;
  done = 0;
  stats.clear();
  start_time = std::chrono::steady_clock::now();
#endif

  try {
    rec(poly, ctx, rat_l, ans, early_return);
  }
  catch(const ExteriorPointFound &) {
  }

#ifdef STATS
  print_stats_snapshot(ctx, rat_l);
#endif

  return ans;
}

template<size_t N>
void run_case(Context<N> &ctx) {
  pair<Int, Int> lo(Int(0), Int(1));
  pair<Int, Int> hi(Int(1), Int(2));

  while(true) {
    pair<Int, Int> mid(hi.first + lo.first, hi.second + lo.second);

    if(mid.first * 2 * N < mid.second) {
      lo = mid;
      continue;
    }

    SearchResult<N> ans = rec_wrapper(ctx, mid, false);
    if(ans && ans->kind == KHitKind::boundary) {
      std::ofstream fout(ctx.output_file, std::ios::app);
      if(!fout) throw std::runtime_error("Failed to open output file: " + ctx.output_file);

      print_vint(ctx.v, fout);
      print_vrat(x_to_pos(ans->x, ctx.v), fout);
      fout << mid.first << "/" << mid.second << "\n";
      return;
    } else if(!ans) {
      lo = mid;
    } else {
      hi = mid;
    }
  }
}

template<size_t N>
Context<N> make_context(const InputContext &input) {
  if(input.n != static_cast<int>(N)) throw std::runtime_error("mismatched input size");
  Context<N> ctx;
  ctx.velocities_file = input.velocities_file;
  ctx.output_file = input.output_file;
  for(int i = 0; i < N; i++) ctx.v[i] = input.v[i];
  return ctx;
}

template<size_t N>
void dispatch_run_case(const InputContext &input) {
  if(input.n == N) {
    auto ctx = make_context<N>(input);
    run_case(ctx);
    return;
  }
  if constexpr (N < MAX_TEMPLATE_N) {
    dispatch_run_case<N + 1>(input);
  } else {
    throw std::runtime_error("Unsupported n=" + std::to_string(input.n) +
                             ". Recompile with a larger MAX_TEMPLATE_N.");
  }
}

} // namespace

int main(int argc, char **argv) {
  InputContext input;
  if(argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>\n";
    return 1;
  }
  input.velocities_file = argv[1];
  input.output_file = argv[2];

  std::ifstream fin(input.velocities_file);
  if(!fin) {
    std::cerr << "Failed to open " << input.velocities_file << "\n";
    return 1;
  }

  std::string line_v;
  while(std::getline(fin, line_v)) {
    std::istringstream iss(line_v);
    input.v.clear();
    Int val = 0;
    while(iss >> val) {
      input.v.push_back(val);
    }
    if(input.v.empty()) continue;
    input.n = static_cast<int>(input.v.size());
    dispatch_run_case<1>(input);
  }

  return 0;
}
