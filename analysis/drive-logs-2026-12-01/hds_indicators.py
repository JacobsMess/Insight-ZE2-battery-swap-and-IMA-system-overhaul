"""Read the four HDS data-list indicator lights from a phone video of the screen.

Rows, top to bottom: Fuel Cut Req, ENG SPD UP REQ, IDLE STOP PERMIT, Brake Switch.
Green = ON, orange = OFF. Frames where exactly four lights are not found are skipped.

Usage: python3 hds_indicators.py video.mp4 out.csv [fps]
"""
from __future__ import annotations

import subprocess
import sys

import numpy as np
from scipy import ndimage

NAMES = ["fuelcut_req", "engspdup_req", "idlestop_permit", "brake"]


def find_lights(frame: np.ndarray) -> list[tuple[float, bool]] | None:
    """Return [(y, is_green)] for a vertical run of four lights, or None."""
    f = frame.astype(int)
    r, g, b = f[..., 0], f[..., 1], f[..., 2]
    orange = (r > 200) & (g < 175) & (b < 120) & (r - g > 65) & (r - b > 110)
    green = (g > 100) & (r < 100) & (b < 100) & (g - r > 50)
    lab, _ = ndimage.label(orange | green)
    blobs = []
    for i, sl in enumerate(ndimage.find_objects(lab), 1):
        ys, xs = np.nonzero(lab[sl] == i)
        h, w = np.ptp(ys) + 1, np.ptp(xs) + 1
        if not 15 <= len(ys) <= 110 or h > 14 or w > 14 or abs(h - w) > 4:
            continue
        ys, xs = ys + sl[0].start, xs + sl[1].start
        blobs.append((xs.mean(), ys.mean(), green[ys, xs].mean() > 0.5))
    blobs.sort(key=lambda q: q[1])
    for j in range(len(blobs) - 3):
        run = np.array(blobs[j:j + 4], dtype=float)
        dy = np.diff(run[:, 1])
        if dy.min() > 5 and dy.max() / dy.min() < 1.35 and np.ptp(run[:, 0]) < 8:
            return [(q[1], bool(q[2])) for q in blobs[j:j + 4]]
    return None


def scan(video: str, fps: float = 5.0, width: int = 360, height: int = 640):
    cmd = ["ffmpeg", "-v", "error", "-i", video, "-vf", f"fps={fps}", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"]
    with subprocess.Popen(cmd, stdout=subprocess.PIPE) as p:
        n = 0
        while (buf := p.stdout.read(width * height * 3)) and len(buf) == width * height * 3:
            lights = find_lights(np.frombuffer(buf, np.uint8).reshape(height, width, 3))
            if lights:
                yield n / fps, [int(on) for _, on in lights]
            n += 1


if __name__ == "__main__":
    fps = float(sys.argv[3]) if len(sys.argv) > 3 else 5.0
    with open(sys.argv[2], "w") as fo:
        fo.write("video_t," + ",".join(NAMES) + "\n")
        for t, states in scan(sys.argv[1], fps):
            fo.write(f"{t:.2f}," + ",".join(map(str, states)) + "\n")
