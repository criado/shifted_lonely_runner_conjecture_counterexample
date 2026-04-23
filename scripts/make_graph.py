#!/usr/bin/env python3

import math
import sys
from collections import defaultdict
from fractions import Fraction
from pathlib import Path


def usage():
  raise SystemExit(f"Usage: {sys.argv[0]} <output_file> [--outlier-k K]")


def parse_args():
  if len(sys.argv) not in (2, 4):
    usage()

  path = Path(sys.argv[1])
  outlier_k = 0

  if len(sys.argv) == 4:
    if sys.argv[2] != "--outlier-k":
      usage()
    outlier_k = int(sys.argv[3])
    if outlier_k < 0:
      raise SystemExit("--outlier-k must be non-negative")

  return path, outlier_k


def parse_records(lines):
  stripped = [line.strip() for line in lines if line.strip()]
  if len(stripped) % 3 != 0:
    raise SystemExit("Expected a multiple of 3 non-empty lines")

  grouped = defaultdict(list)
  for i in range(0, len(stripped), 3):
    velocities = [int(token) for token in stripped[i].split()]
    grouped[sum(velocities)].append(Fraction(stripped[i + 2]))

  for total in grouped:
    grouped[total].sort()

  return dict(sorted(grouped.items()))


def split_outliers(grouped, outlier_k):
  body = {}
  outliers = {}

  for total, values in grouped.items():
    if len(values) <= 2 * outlier_k:
      body[total] = []
      outliers[total] = values
      continue

    k = outlier_k
    body[total] = values[k:len(values) - k]
    outliers[total] = values[:k] + values[len(values) - k:]

  return body, outliers


def add_reciprocal_guides(ax, grouped):
  y_values = [float(value) for values in grouped.values() for value in values]
  if not y_values:
    return

  y_min = min(y_values)
  y_max = max(y_values)
  if y_max <= 0:
    return

  k_start = max(1, math.ceil(1 / y_max))
  k_end = math.floor(1 / y_min)
  guide_values = []

  for k in range(k_start, k_end + 1):
    value = 1 / k
    if y_min <= value <= y_max:
      guide_values.append((k, value))
      ax.axhline(value, color="#9aa4b2", linewidth=0.8, linestyle=":", alpha=0.45, zorder=0)

  if guide_values:
    ax.set_yticks([value for _, value in guide_values])
    ax.set_yticklabels([f"1/{k}" for k, _ in guide_values])


path, outlier_k = parse_args()
grouped = parse_records(path.read_text(encoding="utf-8").splitlines())
if not grouped:
  raise SystemExit("No records found")

try:
  import matplotlib.pyplot as plt
except ImportError as exc:
  raise SystemExit("matplotlib is required for plotting") from exc

plt.rcParams.update({
    "font.size": 15,
    "axes.labelsize": 15,
    "xtick.labelsize": 15,
    "ytick.labelsize": 15,
})

body, outliers = split_outliers(grouped, outlier_k)
x_values = list(grouped.keys())

fig, ax = plt.subplots(figsize=(10, 6))

violin_positions = [x for x in x_values if body[x]]
violin_data = [[float(value) for value in body[x]] for x in violin_positions]
if violin_data:
  parts = ax.violinplot(violin_data, positions=violin_positions, widths=0.8, showmeans=False, showmedians=True)
  for violin in parts["bodies"]:
    violin.set_facecolor("#5b8bd1")
    violin.set_edgecolor("#5b8bd1")
    violin.set_alpha(0.45)
  parts["cmedians"].set_color("#2f3e53")
  parts["cmedians"].set_linewidth(1.0)

if outlier_k > 0:
  for x in x_values:
    ys = [float(value) for value in outliers[x]]
    if ys:
      ax.scatter([x] * len(ys), ys, alpha=0.75, s=16, color="#5b8bd1", edgecolors="white", linewidths=0.4, zorder=3)

add_reciprocal_guides(ax, grouped)

ax.set_xlabel("sum(v)")
ax.set_ylabel("loneliness gap")
ax.set_xticks([x for x in x_values if x % 5 == 0])
ax.set_xlim(min(x_values) - 0.5, max(x_values) + 0.5)

fig.tight_layout()
plt.show()
