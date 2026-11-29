"""Bass remaster of the Heaven Seven soundtrack.

Input is the WAV the player records from the original engine
(remaster/cache/music_original.wav).  The original has its bass almost only as
near-sine fundamentals between 30 and 80 Hz and very little from 90 to 400 Hz,
so on anything without a subwoofer the low end is hardly there.  This script

  * derives harmonics from the bass (2nd to 4th) so the bass line is audible
    on smaller speakers too, and adds them between 60 and 350 Hz,
  * lifts the "body" region around 110 Hz and trims inaudible rumble below 22 Hz,
  * sums everything below 110 Hz to mono (tighter, more headroom),
  * adds a little air above 7 kHz,
  * and limits the result to -1 dBFS without clipping.

All filters are applied forwards and backwards (zero phase), so nothing moves in
time: the picture stays in sync.

Usage: py -3 remaster_audio.py <music_original.wav> <music_remaster.wav> [--bass 1.0] [--air 1.0]
"""
import argparse
import wave

import numpy as np
from scipy import signal
from scipy.ndimage import minimum_filter1d


def read_wav(path):
    with wave.open(path, "rb") as w:
        sr, n, ch = w.getframerate(), w.getnframes(), w.getnchannels()
        if w.getsampwidth() != 2 or ch != 2:
            raise SystemExit("expected 16 bit stereo")
        x = np.frombuffer(w.readframes(n), dtype=np.int16).reshape(-1, 2).astype(np.float64) / 32768.0
    return sr, x


def write_wav(path, sr, x):
    rng = np.random.default_rng(7)
    dither = (rng.random(x.shape) - rng.random(x.shape)) / 32768.0        # TPDF, 1 LSB
    y = np.clip(np.round((x + dither) * 32767.0), -32768, 32767).astype(np.int16)
    with wave.open(path, "wb") as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(sr)
        w.writeframes(y.tobytes())


def zero_phase(sos, x):
    return signal.sosfiltfilt(sos, x, axis=0)


def peaking(sr, f0, gain_db, q):
    """Bell filter (RBJ) as one second-order section."""
    a = 10.0 ** (gain_db / 40.0)
    w0 = 2 * np.pi * f0 / sr
    alpha = np.sin(w0) / (2 * q)
    b = [1 + alpha * a, -2 * np.cos(w0), 1 - alpha * a]
    den = [1 + alpha / a, -2 * np.cos(w0), 1 - alpha / a]
    return np.array([[b[0] / den[0], b[1] / den[0], b[2] / den[0], 1.0, den[1] / den[0], den[2] / den[0]]])


def high_shelf(sr, f0, gain_db, slope=0.8):
    a = 10.0 ** (gain_db / 40.0)
    w0 = 2 * np.pi * f0 / sr
    alpha = np.sin(w0) / 2 * np.sqrt((a + 1 / a) * (1 / slope - 1) + 2)
    cosw = np.cos(w0)
    b0 = a * ((a + 1) + (a - 1) * cosw + 2 * np.sqrt(a) * alpha)
    b1 = -2 * a * ((a - 1) + (a + 1) * cosw)
    b2 = a * ((a + 1) + (a - 1) * cosw - 2 * np.sqrt(a) * alpha)
    a0 = (a + 1) - (a - 1) * cosw + 2 * np.sqrt(a) * alpha
    a1 = 2 * ((a - 1) - (a + 1) * cosw)
    a2 = (a + 1) - (a - 1) * cosw - 2 * np.sqrt(a) * alpha
    return np.array([[b0 / a0, b1 / a0, b2 / a0, 1.0, a1 / a0, a2 / a0]])


def low_shelf(sr, f0, gain_db, slope=0.8):
    a = 10.0 ** (gain_db / 40.0)
    w0 = 2 * np.pi * f0 / sr
    alpha = np.sin(w0) / 2 * np.sqrt((a + 1 / a) * (1 / slope - 1) + 2)
    cosw = np.cos(w0)
    b0 = a * ((a + 1) - (a - 1) * cosw + 2 * np.sqrt(a) * alpha)
    b1 = 2 * a * ((a - 1) - (a + 1) * cosw)
    b2 = a * ((a + 1) - (a - 1) * cosw - 2 * np.sqrt(a) * alpha)
    a0 = (a + 1) + (a - 1) * cosw + 2 * np.sqrt(a) * alpha
    a1 = -2 * ((a - 1) + (a + 1) * cosw)
    a2 = (a + 1) + (a - 1) * cosw - 2 * np.sqrt(a) * alpha
    return np.array([[b0 / a0, b1 / a0, b2 / a0, 1.0, a1 / a0, a2 / a0]])


def envelope(x, sr, attack_ms, release_ms):
    """Peak envelope follower."""
    a = np.exp(-1.0 / (sr * attack_ms / 1000.0))
    r = np.exp(-1.0 / (sr * release_ms / 1000.0))
    env = np.empty_like(x)
    e = 0.0
    ax = np.abs(x)
    for i in range(len(x)):
        v = ax[i]
        e = a * e + (1 - a) * v if v > e else r * e + (1 - r) * v
        env[i] = e
    return env


def limiter(x, sr, ceiling, lookahead_ms=5.0, release_ms=120.0):
    """Stereo-linked look-ahead limiter: the gain is already down when the peak arrives."""
    peak = np.abs(x).max(axis=1)
    need = np.minimum(1.0, ceiling / np.maximum(peak, 1e-9))
    la = int(sr * lookahead_ms / 1000.0)
    need = minimum_filter1d(need, size=2 * la + 1, mode="nearest")           # hold around every peak
    rel = np.exp(-1.0 / (sr * release_ms / 1000.0))
    gain = np.empty_like(need)
    g = 1.0
    for i in range(len(need)):
        g = need[i] if need[i] < g else rel * g + (1 - rel) * need[i]
        gain[i] = g
    win = signal.windows.hann(2 * la + 1)
    padded = np.pad(gain, la, mode="edge")                                    # no dip at start and end
    gain = np.minimum(gain, signal.fftconvolve(padded, win / win.sum(), mode="valid"))   # soften the corners
    gain = np.minimum(gain, need)
    return x * gain[:, None], gain


def band_table(sr, x):
    mono = x.mean(axis=1)
    f, p = signal.welch(mono, sr, nperseg=16384)
    bands = [(20, 45), (45, 90), (90, 200), (200, 400), (400, 2000), (2000, 7000), (7000, 20000)]
    return {b: p[(f >= b[0]) & (f < b[1])].sum() for b in bands}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--bass", type=float, default=1.3, help="strength of the bass treatment (0 = off)")
    ap.add_argument("--air", type=float, default=-0.5, help="treble: 1 = +3 dB above 7 kHz, -1 = -3 dB above 5 kHz")
    ap.add_argument("--sub", type=float, default=2.0, help="deep bass below about 80 Hz, dB")
    ap.add_argument("--level", type=float, default=-2.0, help="level of the midrange relative to the original, dB")
    a = ap.parse_args()

    sr, x = read_wav(a.src)
    before = band_table(sr, x)
    rms_in = np.sqrt((x ** 2).mean())
    mid_in = np.sqrt((zero_phase(signal.butter(4, [400, 2000], "band", fs=sr, output="sos"), x) ** 2).mean())

    # rumble out, then split at 110 Hz; "top" is what remains, so low + top is exactly the input
    x = zero_phase(signal.butter(2, 22, "high", fs=sr, output="sos"), x)
    low = zero_phase(signal.butter(4, 110, "low", fs=sr, output="sos"), x)
    top = x - low
    low_mono = low.mean(axis=1)

    # harmonics of the bass: normalise by the envelope so the shaper sees a full-scale wave at any
    # level, shape with Chebyshev polynomials (a sine comes out as its 2nd/3rd/4th harmonic), put the
    # level back, keep 60..350 Hz
    env = np.maximum(envelope(low_mono, sr, 4.0, 90.0), 1e-5)
    u = np.clip(low_mono / (env * 1.15), -1.0, 1.0)
    shaped = 0.60 * (2 * u ** 2 - 1) + 0.50 * (4 * u ** 3 - 3 * u) + 0.22 * (8 * u ** 4 - 8 * u ** 2 + 1)
    harm = shaped * env
    harm = zero_phase(signal.butter(3, [60, 350], "band", fs=sr, output="sos"), harm)
    low_rms = np.sqrt((low_mono ** 2).mean())
    harm *= a.bass * 0.55 * low_rms / max(np.sqrt((harm ** 2).mean()), 1e-9)   # about -5 dB below the bass

    # even out the bass itself (2.5:1 above its typical level, slow enough not to pump), so the
    # limiter at the end has little to do; make-up keeps the average bass level
    bass = low_mono + harm
    b_env = envelope(bass, sr, 10.0, 160.0)
    thr = 1.25 * np.sqrt((bass ** 2).mean())
    over = np.maximum(b_env / thr, 1.0)
    comp = over ** (1.0 / 3.5 - 1.0)
    comp = zero_phase(signal.butter(1, 30, "low", fs=sr, output="sos"), comp)       # smooth gain curve
    b_rms = np.sqrt((bass ** 2).mean())
    bass = bass * comp
    bass *= b_rms / np.sqrt((bass ** 2).mean())

    y = top + bass[:, None]

    # body around 110 Hz (bell filters run twice with zero phase, so each pass does half)
    if a.bass > 0:
        y = zero_phase(peaking(sr, 110.0, 2.0 * a.bass, 0.8), y)
        y = zero_phase(peaking(sr, 200.0, 0.75 * a.bass, 0.9), y)
    if a.sub != 0:                                   # deep bass (below about 80 Hz), in dB
        y = zero_phase(low_shelf(sr, 80.0, a.sub / 2.0), y)
    if a.air != 0:                                   # treble shelf: positive lifts, negative tames
        y = zero_phase(high_shelf(sr, 5000.0 if a.air < 0 else 7000.0, 1.5 * a.air), y)

    # slightly above the original's average level (so the deepest bass does not end up quieter
    # than before), peaks held at -1 dBFS
    # reference for the level is the midrange (400-2000 Hz), which the bass work leaves alone:
    # voices and melody stay where they were, the bass comes on top
    mid = signal.butter(4, [400, 2000], "band", fs=sr, output="sos")
    mid_now = np.sqrt((zero_phase(mid, y) ** 2).mean())
    y *= (mid_in * 10 ** (a.level / 20.0)) / mid_now
    y, gain = limiter(y, sr, 10 ** (-1.0 / 20.0))

    write_wav(a.dst, sr, y)
    after = band_table(sr, y)
    print("band        before    after   change")
    tb, ta = sum(before.values()), sum(after.values())
    for b in before:
        print("%5d-%5d Hz %6.1f dB %6.1f dB  %+5.1f dB" % (b[0], b[1], 10 * np.log10(before[b] / tb), 10 * np.log10(after[b] / ta),
                                                         10 * np.log10(after[b] / before[b])))
    mono = y.mean(axis=1)
    print("peak %.3f (%.2f dBFS), rms %.1f dBFS (was %.1f), samples at full scale: %d" % (
        np.abs(y).max(), 20 * np.log10(np.abs(y).max()), 20 * np.log10(np.sqrt((y ** 2).mean())),
        20 * np.log10(rms_in), int((np.abs(y) >= 0.9999).sum())))
    gdb = 20 * np.log10(gain)
    print("limiter: more than 1 dB down in %.1f %% of the time, more than 3 dB in %.2f %%, strongest %.1f dB" % (
        100.0 * (gdb < -1).mean(), 100.0 * (gdb < -3).mean(), gdb.min()))
    print("length %d samples (input %d)" % (len(y), len(x)))


if __name__ == "__main__":
    main()
