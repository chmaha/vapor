#!/usr/bin/env python3
"""Compares folders of 24-bit WAV files with the first folder: python3 tools/compare.py REFERENCE OTHER ..."""
import sys
from pathlib import Path

import numpy as np

LIMIT_DB = -80.0


def samples(path):
    b = path.read_bytes()
    at = 12
    while b[at:at + 4] != b"data":
        at += 8 + int.from_bytes(b[at + 4:at + 8], "little")
    d = np.frombuffer(b[at + 8:at + 8 + int.from_bytes(b[at + 4:at + 8], "little")], np.uint8).reshape(-1, 3).astype(np.int32)
    return ((d[:, 0] << 8 | d[:, 1] << 16 | d[:, 2] << 24) >> 8).astype(float)


def main():
    reference, *others = map(Path, sys.argv[1:])
    files = sorted(p.relative_to(reference) for p in reference.rglob("*.wav"))
    assert files and others, "nothing to compare"
    bad = 0
    for other in others:
        for f in files:
            a, b = samples(reference / f), samples(other / f)
            db = 10 * np.log10(((a - b) ** 2).sum() / (a ** 2).sum() + 1e-20) if len(a) == len(b) else np.inf
            bad += db > LIMIT_DB
            print(f"{db:8.1f} dB  {other.name}  {f}")
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
