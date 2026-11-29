"""Run the original engine headless through h7host.dll and collect frames/timings.

Usage: py -3 bench.py --w 1920 --h 1056 --frames 120 --fps 30 --seek 20000 --dump-every 30
"""
import argparse
import glob
import os
import subprocess
import sys

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RUN = os.path.join(ROOT, "build", "run")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--w", type=int, default=800)
    ap.add_argument("--h", type=int, default=440)
    ap.add_argument("--fps", type=float, default=30.0)
    ap.add_argument("--frames", type=int, default=120)
    ap.add_argument("--seek", type=float, default=0.0, help="demo start time in ms")
    ap.add_argument("--dump-every", type=int, default=0)
    ap.add_argument("--flags", default="w 3", help="engine command line switches")
    ap.add_argument("--tag", default=None)
    ap.add_argument("--timeout", type=float, default=300.0)
    ap.add_argument("--thumb", type=int, default=0, help="also write PNG thumbnails this wide")
    a = ap.parse_args()

    tag = a.tag or f"{a.w}x{a.h}_s{int(a.seek)}"
    out = os.path.join(ROOT, "build", "frames", tag)
    os.makedirs(out, exist_ok=True)
    for f in glob.glob(os.path.join(out, "frame_*")):
        os.remove(f)

    env = dict(os.environ, H7_W=str(a.w), H7_H=str(a.h), H7_FPS=str(a.fps),
               H7_FRAMES=str(a.frames), H7_SEEK_MS=str(a.seek),
               H7_DUMP_EVERY=str(a.dump_every), H7_OUT=out)
    exe = os.path.join(RUN, "h7engine.exe")
    try:
        r = subprocess.run([exe] + a.flags.split(), cwd=RUN, env=env, timeout=a.timeout)
        print(f"exit code {r.returncode} (0x{r.returncode & 0xFFFFFFFF:08X})")
    except subprocess.TimeoutExpired:
        print(f"TIMEOUT after {a.timeout}s - process killed")

    log = os.path.join(out, "h7host.log")
    if os.path.exists(log):
        lines = open(log, encoding="latin1").read().splitlines()
        frames = [l for l in lines if l.startswith("F ")]
        for l in lines:
            if not l.startswith("F "):
                print("  " + l)
        print(f"  ({len(frames)} frame lines)")
    for bmp in sorted(glob.glob(os.path.join(out, "frame_*.bmp"))):
        im = Image.open(bmp).convert("RGB")
        im.save(bmp[:-4] + ".png")
        if a.thumb:
            t = im.copy()
            t.thumbnail((a.thumb, a.thumb), Image.LANCZOS)
            t.save(bmp[:-4] + "_thumb.jpg", quality=88)
        os.remove(bmp)
    print("frames in", out)


if __name__ == "__main__":
    sys.exit(main())
