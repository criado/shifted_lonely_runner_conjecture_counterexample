#!/usr/bin/env python3

import argparse
import math
from fractions import Fraction
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.animation as animation
import matplotlib.pyplot as plt
from matplotlib.patches import Circle, Wedge


def parse_input():
  try:
    velocities = [int(token) for token in input().split()]
    positions = [Fraction(token) for token in input().split()]
    loneliness_gap = Fraction(input().strip())
  except EOFError as exc:
    raise SystemExit("Expected three non-empty lines on stdin: velocities, positions, loneliness gap.") from exc

  if not velocities or len(velocities) != len(positions):
    raise SystemExit("Velocities and positions must be non-empty and have the same length.")

  return velocities, positions, loneliness_gap


def angle_from_position(pos):
  return math.pi / 2 - 2 * math.pi * pos


def point_on_track(pos, radius):
  angle = angle_from_position(pos)
  return radius * math.cos(angle), radius * math.sin(angle)


def build_writer(output_file, fps):
  suffix = output_file.suffix.lower()
  if suffix in ("", ".mp4"):
    return animation.FFMpegWriter(
        fps=fps,
        codec="libx264",
        extra_args=["-pix_fmt", "yuv420p", "-profile:v", "main", "-movflags", "+faststart"],
    )
  if suffix == ".gif":
    return animation.PillowWriter(fps=fps)
  raise SystemExit("Unsupported output format. Use .mp4 for video or .gif for GIF output.")

parser = argparse.ArgumentParser(
    description="Render an animation for one zono.cpp solution record read from stdin.")
parser.add_argument(
    "output_file",
    type=Path,
    nargs="?",
    default=Path("animation.mp4"),
    help="Where to write the animation. Defaults to animation.mp4")
parser.add_argument("--seconds", type=float, default=12.0, help="Animation duration in seconds")
parser.add_argument("--fps", type=int, default=60, help="Frames per second in the output animation")
parser.add_argument("--size", type=float, default=6.0, help="Figure size in inches")
args = parser.parse_args()

if args.seconds <= 0:
  raise SystemExit("--seconds must be positive")
if args.fps <= 0:
  raise SystemExit("--fps must be positive")

velocities, positions, loneliness_gap = parse_input()
n = len(velocities)
frame_count = max(1, round(args.seconds * args.fps))

fig, ax = plt.subplots(figsize=(args.size, args.size))
ax.set_aspect("equal")
ax.axis("off")

track_radius = 1.0
marker_radius = 0.055 if n <= 8 else 0.045
label_radius = 1.17
company_half_angle = 360 * float(loneliness_gap)

track = Circle((0, 0), track_radius, fill=False, linewidth=2.0, edgecolor="#3b4b63")
company = Wedge(
    (0, 0),
    track_radius + 0.04,
    90 - company_half_angle,
    90 + company_half_angle,
    width=0.12,
    facecolor="#8fb3e8",
    edgecolor="none",
    alpha=0.35,
)
stationary = Circle((0, track_radius), marker_radius * 1.1, facecolor="#2f3e53", edgecolor="white", linewidth=0.8)

ax.add_patch(company)
ax.add_patch(track)
ax.add_patch(stationary)

ax.text(0, track_radius + 0.17, "0", ha="center", va="bottom", fontsize=10, color="#2f3e53")

cmap = plt.get_cmap("tab10")
runner_dots = []
runner_labels = []
for idx, speed in enumerate(velocities):
  color = cmap(idx % 10)
  dot = Circle((0, 0), marker_radius, facecolor=color, edgecolor="white", linewidth=0.8, zorder=3)
  label = ax.text(0, 0, str(speed), ha="center", va="center", fontsize=8, color=color, fontweight="bold")
  ax.add_patch(dot)
  runner_dots.append(dot)
  runner_labels.append(label)

title = ax.text(0, 1.38, f"n={n}, sum v={sum(velocities)}, loneliness gap={loneliness_gap}",
                ha="center", va="center", fontsize=11, color="#2f3e53")

ax.set_xlim(-1.4, 1.4)
ax.set_ylim(-1.4, 1.45)

def update(frame_idx):
  artists = [title]
  for idx, speed in enumerate(velocities):
    pos = float((positions[idx] + Fraction(frame_idx * speed, frame_count)) % 1)
    x, y = point_on_track(pos, track_radius)
    lx, ly = point_on_track(pos, label_radius)
    runner_dots[idx].center = (x, y)
    runner_labels[idx].set_position((lx, ly))
    artists.append(runner_dots[idx])
    artists.append(runner_labels[idx])
  return artists

ani = animation.FuncAnimation(fig, update, frames=frame_count, interval=1000 / args.fps, blit=False)

try:
  writer = build_writer(args.output_file, args.fps)
except Exception as exc:
  if args.output_file.suffix.lower() == ".gif":
    raise SystemExit("Saving GIFs requires Pillow to be installed.") from exc
  raise SystemExit("Saving MP4 files requires ffmpeg to be installed.") from exc

args.output_file.parent.mkdir(parents=True, exist_ok=True)
ani.save(args.output_file, writer=writer)
plt.close(fig)
