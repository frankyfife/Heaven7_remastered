"""Find out where a frame depends on more than its time stamp.

For a list of demo times T the same frame is rendered three ways:
  A  dense history   (60 fps for 0.8 s up to T)
  B  sparse history  (7.5 fps for 0.8 s up to T)
  C  no history      (jump straight to T)
and the images are compared.  Usage: py -3 survey_state.py [step_s] [w] [h]
"""
import os
import shutil
import subprocess
import sys

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RUN = os.path.join(ROOT, "build", "run")
TMP = os.path.join(ROOT, "build", "frames", "_survey")


def render(w, h, seek_ms, fps, frames, render_every=1):
    """Render `frames` frames, return the last one as an int array (or None).

    render_every=N > 1: only every Nth frame is traced, the others are stepped
    (the last frame index must then be a multiple of N).
    """
    shutil.rmtree(TMP, ignore_errors=True)
    os.makedirs(TMP)
    env = dict(os.environ, H7_W=str(w), H7_H=str(h), H7_FPS=str(fps), H7_FRAMES=str(frames),
               H7_SEEK_MS=str(seek_ms), H7_DUMP_EVERY=str(max(frames - 1, 1)), H7_OUT=TMP,
               H7_RENDER_EVERY=str(render_every), H7_MODE="bench")
    try:
        subprocess.run([os.path.join(RUN, "h7engine.exe"), "w", "3"], cwd=RUN, env=env, timeout=120)
    except subprocess.TimeoutExpired:
        return None
    f = os.path.join(TMP, "frame_%05d.bmp" % (frames - 1))
    if not os.path.exists(f):
        return None
    return np.asarray(Image.open(f).convert("RGB")).astype(np.int16)


def cmp(a, b):
    if a is None or b is None:
        return "   n/a          "
    d = np.abs(a - b)
    return "%5.2f%% max %3d" % (100.0 * (d.max(axis=2) > 0).mean(), d.max())


def main():
    step = float(sys.argv[1]) if len(sys.argv) > 1 else 3.0
    w = int(sys.argv[2]) if len(sys.argv) > 2 else 480
    h = int(sys.argv[3]) if len(sys.argv) > 3 else 264
    print("   T[s]   sparse-vs-dense   jump-vs-dense")
    t = step
    while t < 166.0:
        T = int(t * 1000)
        a = render(w, h, T - 800, 60.0, 49)
        if a is None:
            print("%7.1f   (demo over)" % t)
            break
        b = render(w, h, T - 800, 7.5, 7)
        c = render(w, h, T, 60.0, 1)
        print("%7.1f   %s   %s" % (t, cmp(b, a), cmp(c, a)), flush=True)
        t += step
    shutil.rmtree(TMP, ignore_errors=True)


if __name__ == "__main__":
    main()
