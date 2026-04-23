#!/usr/bin/env python3

import sys
from fractions import Fraction
from pathlib import Path

def parse_records(lines):
  stripped = [line.strip() for line in lines if line.strip()]

  records= []
  for i in range(0, len(stripped), 3):
    records.append((stripped[i], stripped[i + 1], stripped[i + 2]))
  return records

if len(sys.argv) != 2:
  raise SystemExit(f"Usage: {sys.argv[0]} <output_file>")

path = Path(sys.argv[1])
records = parse_records(path.read_text().splitlines())
records.sort(key=lambda rec: Fraction(rec[2]))

with path.open("w", encoding="utf-8") as fout:
  for velocities, x_values, l_value in records:
    fout.write(f"{velocities}\n{x_values}\n{l_value}\n")
