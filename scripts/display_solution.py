# A script to display a pretty picture with the intervals of each runner
# Receives the speeds and the x values, in the same format the cpp outputs
# This script was 90% machine-generated.

from __future__ import annotations

import math
from fractions import Fraction
from typing import Iterable, List, Sequence, Tuple

import matplotlib.pyplot as plt

v= list(map(int,input().split()))
n= len(v)
pos=list(map(Fraction,input().split()))
x= [(1-pos[i])/v[i] for i in range(n)]
l= Fraction(input())

def greedy_intervals(offset: Fraction, speed: int, margin: Fraction) -> List[Tuple[float, float]]:
  """Intervals from greed.py logic: [(k+l)/v + x, (k+1-l)/v + x] over relevant k."""
  intervals: List[Tuple[float, float]] = []
  # k range chosen to cover all windows intersecting [0,1].
  k_min = math.floor(-speed * offset - 2)
  k_max = math.ceil(speed * (1 - offset) + 2)

  for k in range(k_min, k_max + 1):
    start = offset + Fraction(k + margin, speed)
    end = offset + Fraction(k + 1 - margin, speed)
    if end < 0 or start > 1:
      continue
    intervals.append((float(max(start, 0)), float(min(end, 1))))
  return intervals

def complement_intervals(intervals: List[Tuple[float, float]], start: float = 0.0, end: float = 1.0) -> List[Tuple[float, float]]:
  """Return gaps in [start,end] not covered by intervals."""
  if not intervals:
    return [(start, end)]

  intervals = sorted(intervals)
  merged: List[Tuple[float, float]] = []
  cur_start, cur_end = intervals[0]
  for a, b in intervals[1:]:
    if a <= cur_end:
      cur_end = max(cur_end, b)
    else:
      merged.append((cur_start, cur_end))
      cur_start, cur_end = a, b
  merged.append((cur_start, cur_end))

  gaps: List[Tuple[float, float]] = []
  cursor = start
  for a, b in merged:
    if b <= start or a >= end:
      continue
    a_clamped = max(a, start)
    b_clamped = min(b, end)
    if cursor < a_clamped:
      gaps.append((cursor, a_clamped))
    cursor = max(cursor, b_clamped)
  if cursor < end:
    gaps.append((cursor, end))
  return gaps


def plot_solution(x_values: Sequence[Fraction]) -> None:
  assert len(x_values) == len(v)

  k_segments = 4
  segment_width = 1 / k_segments
  fig, axes = plt.subplots(k_segments, 1, figsize=(10, 2.2 * k_segments), sharey=True)
  if k_segments == 1:
    axes = [axes]

  all_intervals = []
  for idx, (speed, offset) in enumerate(zip(v, x_values)):
    intervals = greedy_intervals(offset, speed, l)
    gaps = complement_intervals(intervals, 0.0, 1.0)
    all_intervals.append((idx, gaps))

  for seg_idx, ax in enumerate(axes):
    seg_start = seg_idx * segment_width
    seg_end = (seg_idx + 1) * segment_width

    ax.set_title(f"Segment {seg_idx + 1}: t in [{seg_start:.3f}, {seg_end:.3f}]")
    ax.set_xlim(seg_start, seg_end)
    ax.set_ylim(-0.5, len(v) - 0.5)
    ax.invert_yaxis()
    endpoints: List[float] = [seg_start, seg_end]

    for idx, intervals in all_intervals:
      for start, end in intervals:
        clipped_start = max(start, seg_start)
        clipped_end = min(end, seg_end)
        if clipped_end <= clipped_start:
          continue
        ax.hlines(idx, clipped_start, clipped_end, colors="tab:blue", linewidth=3)
        endpoints.extend([clipped_start, clipped_end])

    for x in endpoints:
      if seg_start <= x <= seg_end:
        ax.axvline(x, color="tab:gray", linestyle=":", linewidth=1, alpha=0.6)

    if seg_idx == k_segments - 1:
      ax.set_xlabel("time")
    ax.set_yticks(list(range(len(v))))
    ax.set_yticklabels([str(speed) for speed in v])
    ax.grid(True, axis="x", linestyle="--", alpha=0.3)

  fig.tight_layout(h_pad=0.8)
  plt.show()


def main() -> None:
  plot_solution(x)

if __name__ == "__main__":
  main()
