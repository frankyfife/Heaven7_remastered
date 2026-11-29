"""Profile the engine with the sampler built into h7host.dll.

Usage: py -3 profile.py <seek_ms> [frames] [w] [h]
Prints where the engine thread spends its time (by code address) and the most
common call chains (return addresses found on the stack).
"""
import collections
import os
import shutil
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RUN = os.path.join(ROOT, "build", "run")
OUT = os.path.join(ROOT, "build", "frames", "_profile")


def main():
    seek = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    frames = int(sys.argv[2]) if len(sys.argv) > 2 else 240
    w = int(sys.argv[3]) if len(sys.argv) > 3 else 1920
    h = int(sys.argv[4]) if len(sys.argv) > 4 else 1056
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)
    env = dict(os.environ, H7_W=str(w), H7_H=str(h), H7_FPS="60", H7_FRAMES=str(frames),
               H7_SEEK_MS=str(seek), H7_DUMP_EVERY="0", H7_OUT=OUT, H7_PROFILE="1", H7_MODE="bench", H7_RENDER_EVERY=os.environ.get("H7_RENDER_EVERY", "1"))
    subprocess.run([os.path.join(RUN, "h7engine.exe"), "w", "3"], cwd=RUN, env=env, timeout=600)
    raw = open(os.path.join(OUT, "profile.bin"), "rb").read()
    recs = [struct.unpack_from("<8I", raw, i) for i in range(0, len(raw) - 31, 32)]
    n = len(recs)
    print(f"{n} samples at seek {seek} ms, {w}x{h}")

    buckets = collections.Counter()
    outside = 0
    for r in recs:
        if 0x401000 <= r[0] < 0x40F000:
            buckets[r[0] & ~0x3F] += 1
        else:
            outside += 1
    print(f"outside engine code (host/system): {100.0 * outside / n:.1f}%")
    print("hot code (64-byte buckets):")
    for a, c in buckets.most_common(24):
        print(f"  {a:08X}  {100.0 * c / n:5.1f}%")

    # inclusive time per return address = share of samples that have it on the stack
    incl = collections.Counter()
    for r in recs:
        for a in set(x for x in r[1:] if x):
            incl[a] += 1
    print("return addresses on stack (inclusive):")
    for a, c in incl.most_common(24):
        print(f"  {a:08X}  {100.0 * c / n:5.1f}%")
    chains = collections.Counter(tuple(x for x in r[1:] if x) for r in recs)
    print("most common call chains (innermost first):")
    for ch, c in chains.most_common(10):
        print(f"  {100.0 * c / n:5.1f}%  " + " <- ".join("%08X" % x for x in ch))


if __name__ == "__main__":
    main()

