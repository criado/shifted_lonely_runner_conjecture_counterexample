#!/usr/bin/env python3

import math
import sys
from fractions import Fraction
from pathlib import Path


if len(sys.argv) != 2:
  raise SystemExit(f"Usage: {sys.argv[0]} <output_file>")


def parse_records(lines):
  stripped = [line.strip() for line in lines if line.strip()]
  if len(stripped) % 3 != 0:
    raise SystemExit("Expected a multiple of 3 non-empty lines")

  records = []
  for i in range(0, len(stripped), 3):
    velocities = [int(token) for token in stripped[i].split()]
    records.append((len(velocities), Fraction(stripped[i + 2])))
  return records


def add_reciprocal_guides(ax, y_values):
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


def add_reference_curves(ax, x_min, x_max):
  colors = ["#b56576", "#6d597a", "#355070", "#457b9d"]
  sample_count = max(200, 40 * (x_max - x_min + 1))
  x_values = [x_min + (x_max - x_min) * i / (sample_count - 1) for i in range(sample_count)]

  for shift, color in enumerate(colors):
    y_values = [1 / (x + shift) for x in x_values]
    label = "1/x" if shift == 0 else f"1/(x+{shift})"
    ax.plot(x_values, y_values, color=color, linewidth=1.0, alpha=0.85, label=label, zorder=1)


records = parse_records(Path(sys.argv[1]).read_text(encoding="utf-8").splitlines())
if not records:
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
    "legend.fontsize": 13,
})

x_values = [n for n, _ in records]
y_values = [float(l_value) for _, l_value in records]

fig, ax = plt.subplots(figsize=(10, 6))

ax.scatter(
    x_values,
    y_values,
    alpha=0.75,
    s=16,
    color="#5b8bd1",
    edgecolors="white",
    linewidths=0.4,
    zorder=3,
)

add_reciprocal_guides(ax, y_values)
add_reference_curves(ax, min(x_values), max(x_values))

ax.set_xlabel("len(v)")
ax.set_ylabel("loneliness gap")
ax.set_xticks(sorted(set(x_values)))
ax.set_xlim(min(x_values) - 0.25, max(x_values) + 0.25)
ax.legend(loc="upper right")

fig.tight_layout()
plt.show()
