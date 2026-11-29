"""More "pep" for the Heaven Seven soundtrack without touching its tonal balance.

Three independent steps, each off at 0:

  --punch   lifts the first milliseconds of every hit (drums, plucked notes); what
            follows the attack stays as it is
  --width   raises what differs between left and right (above 200 Hz only, so the
            bass stays where it is)
  --dense   gentle compression in three bands: quiet detail comes up a little
  --treble  shelf above 5 kHz in dB (negative = tamer)

Everything is zero phase or symmetric in time, so the picture stays in sync.

Usage: py -3 pep_audio.py <in.wav> <out.wav> [--punch 1] [--width 1] [--dense 0] [--treble -1.5] [--gain-db x]
       --gain-db fixes the overall gain (to compare variants at equal loudness);
       without it the gain is as high as the peaks allow, at most 0 dB.
"""
import argparse

import numpy as np
from scipy import signal
from scipy.ndimage import gaussian_filter1d

from remaster_audio import read_wav, write_wav, zero_phase, high_shelf, limiter


def db(v):
    return 20 * np.log10(np.maximum(v, 1e-12))


def punch(x, sr, amount):
    """Gain that follows fast-envelope / slow-envelope: above 1 only while a sound sets in."""
    det = zero_phase(signal.butter(2, 150, "high", fs=sr, output="sos"), x.mean(axis=1))
    a = np.abs(det)
    fast = gaussian_filter1d(a, sr * 0.002)                      # symmetric: rises just before the hit
    k = np.exp(-1.0 / (sr * 0.045))
    slow = signal.lfilter([1 - k], [1, -k], a)                   # trails behind
    slow = np.maximum(slow, 10 ** (-60 / 20))                    # nothing to lift in silence
    g_db = np.clip(0.45 * amount * (db(fast) - db(slow)), 0.0, 4.5 * amount)
    g_db = gaussian_filter1d(g_db, sr * 0.0015)
    return x * (10 ** (g_db / 20))[:, None], g_db


def width(x, sr, amount):
    mid, side = x.mean(axis=1), (x[:, 0] - x[:, 1]) * 0.5
    hi = zero_phase(signal.butter(2, 200, "high", fs=sr, output="sos"), side)
    side = side + hi * (10 ** (2.5 * amount / 20) - 1.0)
    return np.stack([mid + side, mid - side], axis=1)


def dense(x, sr, amount):
    lo = zero_phase(signal.butter(2, 200, "low", fs=sr, output="sos"), x)
    hi = zero_phase(signal.butter(2, 4000, "high", fs=sr, output="sos"), x)
    out = np.zeros_like(x)
    for band in (lo, x - lo - hi, hi):
        lvl = np.sqrt(gaussian_filter1d((band ** 2).mean(axis=1), sr * 0.060))     # level over about 150 ms
        ref = np.sqrt((band ** 2).mean())
        rel = db(np.maximum(lvl, ref * 10 ** (-30 / 20))) - db(ref)                # dB above the band's average
        g_db = np.clip(-0.30 * amount * rel, -4.0, 4.0)                            # louder parts down, quieter up
        y = band * (10 ** (g_db / 20))[:, None]
        out += y * ref / max(np.sqrt((y ** 2).mean()), 1e-12)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--punch", type=float, default=1.0)
    ap.add_argument("--width", type=float, default=1.0)
    ap.add_argument("--dense", type=float, default=0.0)
    ap.add_argument("--treble", type=float, default=-1.5)
    ap.add_argument("--gain-db", type=float, default=None)
    a = ap.parse_args()

    sr, x = read_wav(a.src)
    y = x.copy()
    if a.dense > 0:
        y = dense(y, sr, a.dense)
    g_db = np.zeros(len(y))
    if a.punch > 0:
        y, g_db = punch(y, sr, a.punch)
    if a.width > 0:
        y = width(y, sr, a.width)
    if a.treble != 0:
        y = zero_phase(high_shelf(sr, 5000.0, a.treble / 2.0), y)       # runs twice: half per pass

    ceiling = 10 ** (-0.3 / 20)
    peak = np.abs(y).max()
    gain = db(min(1.0, ceiling / peak)) if a.gain_db is None else a.gain_db
    y = y * 10 ** (gain / 20)
    y, lim = limiter(y, sr, ceiling, lookahead_ms=2.0, release_ms=60.0)
    write_wav(a.dst, sr, y)

    def stats(v):
        m, s = v.mean(axis=1), (v[:, 0] - v[:, 1]) * 0.5
        rms = np.sqrt((v ** 2).mean())
        return db(np.abs(v).max()), db(rms), db(np.abs(v).max() / rms), db(np.sqrt((s ** 2).mean()) / np.sqrt((m ** 2).mean()))
    print("            peak dBFS   rms dBFS   crest dB   side/mid dB")
    print("input       %8.2f   %8.2f   %8.2f   %8.2f" % stats(x))
    print("output      %8.2f   %8.2f   %8.2f   %8.2f" % stats(y))
    print("gain %.2f dB; attack lift: above 1 dB in %.1f %% of the time, strongest %.1f dB; limiter strongest %.2f dB, below -0.5 dB in %.3f %%" % (
        gain, 100.0 * (g_db > 1).mean(), g_db.max(), db(lim.min()), 100.0 * (db(lim) < -0.5).mean()))
    f, p0 = signal.welch(x.mean(axis=1), sr, nperseg=16384)
    _, p1 = signal.welch(y.mean(axis=1), sr, nperseg=16384)
    for lo_f, hi_f in [(20, 90), (90, 400), (400, 2000), (2000, 7000), (7000, 20000)]:
        sel = (f >= lo_f) & (f < hi_f)
        print("%5d-%5d Hz %+5.1f dB" % (lo_f, hi_f, 10 * np.log10(p1[sel].sum() / p0[sel].sum()) - gain))


if __name__ == "__main__":
    main()
