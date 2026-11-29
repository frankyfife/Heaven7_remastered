"""Redraw the demo's letters from a real typeface and pack them for the host DLL.

The engine carries its letters as 48 pixel tall bitmaps.  They are Arial-like
(every character is recognised reliably against Arial), a little lighter and
about 15-20 % wider.  For each bitmap this tool

  1. finds the character by comparing with Arial,
  2. renders that character large, thins the outline slightly,
  3. fits it into the exact ink box of the original bitmap (so position, size
     and spacing stay what the demo intended),
  4. stores it as a distance field at 4x the bitmap size.

The host looks a bitmap up by a hash of its bytes and draws from the distance
field at any size.  Bitmaps that are not recognised are left to the host's
fallback (contour smoothing).

Input:  directory with spritemap_*_<w>x48_s<stride>.raw (host, H7_DUMP_SPRITES=1)
Usage:  py -3 make_glyphs.py <dump dir> <out header> <preview png>
"""
import glob
import os
import re
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont
from scipy import ndimage

FONT = r"C:\Windows\Fonts\arial.ttf"
CANDIDATES = "abcdefghijklmnopqrstuvwxyz0123456789.,?!-:'"
EM = 1200                    # size the characters are rendered at
THIN = 0.013                 # outline moved inwards by this fraction of the em (lighter weight)
M = 4                        # master scale: 4 x the 48 pixel bitmap
SDF_UNITS = 8                # distance field resolution: 1/8 master pixel


def fnv1a(data):
    h = 0x811C9DC5
    for b in data:
        h = ((h ^ b) * 0x01000193) & 0xFFFFFFFF
    return h


def bbox(a, thr=0.5):
    ys, xs = np.nonzero(a > thr)
    return xs.min(), ys.min(), xs.max() + 1, ys.max() + 1


def soft_bbox(g):
    """Ink box of an anti-aliased bitmap with sub-pixel edges."""
    def ext(p):
        idx = np.nonzero(p > 0.5)[0]
        lo, hi = idx[0], idx[-1]
        lo_f = lo + (1.0 - min(1.0, p[lo - 1] * 2)) - 1.0 + 0.5 if lo > 0 else float(lo)
        hi_f = hi + 1 + (min(1.0, p[hi + 1] * 2)) - 0.5 if hi + 1 < len(p) else float(hi + 1)
        return max(0.0, lo_f), hi_f
    x0, x1 = ext(g.max(axis=0))
    y0, y1 = ext(g.max(axis=1))
    return x0, y0, x1, y1


def render_char(font, ch):
    im = Image.new("L", (EM * 2, EM * 2), 0)
    ImageDraw.Draw(im).text((EM // 2, EM // 4), ch, fill=255, font=font)
    a = np.asarray(im) > 127
    if not a.any():
        return None
    x0, y0, x1, y1 = bbox(a)
    a = np.pad(a[y0:y1, x0:x1], 4)
    thin = ndimage.distance_transform_edt(a) > THIN * EM
    if not thin.any():
        return None
    x0, y0, x1, y1 = bbox(thin)
    return thin[y0:y1, x0:x1]


def identify(g, shapes):
    gx0, gy0, gx1, gy1 = bbox(g)
    ow, oh = gx1 - gx0, gy1 - gy0
    best = (0.0, None)
    for ch, s in shapes.items():
        if abs(np.log((s.shape[1] / s.shape[0]) / (ow / oh))) > 0.40:
            continue
        r = np.asarray(Image.fromarray((s * 255).astype(np.uint8)).resize((ow, oh), Image.BOX)).astype(np.float32) / 255.0
        ref = g[gy0:gy1, gx0:gx1]
        sc = 1.0 - np.abs(r - ref).mean() / max(ref.mean(), 0.05) / 2
        if sc > best[0]:
            best = (sc, ch)
    return best


def master(g, shape):
    """Distance field of the character fitted into the ink box of bitmap g, at M x size."""
    h, w = g.shape
    x0, y0, x1, y1 = soft_bbox(g)
    W, H = w * M, h * M
    # supersampled canvas (3x) for a precise fit, then distance transform
    S = 3
    tw = max(1, int(round((x1 - x0) * M * S)))
    th = max(1, int(round((y1 - y0) * M * S)))
    big = np.zeros((H * S, W * S), np.uint8)
    fit = np.asarray(Image.fromarray((shape * 255).astype(np.uint8)).resize((tw, th), Image.LANCZOS)) > 127
    px, py = int(round(x0 * M * S)), int(round(y0 * M * S))
    tw = min(tw, W * S - px)
    th = min(th, H * S - py)
    big[py:py + th, px:px + tw] = fit[:th, :tw]
    inside = big > 0
    d = (ndimage.distance_transform_edt(inside) - ndimage.distance_transform_edt(~inside)) / S
    d = d - np.sign(d) * 0.5 / S                                   # distance to the edge between samples
    d = d.reshape(H, S, W, S).mean(axis=(1, 3))                     # back to master resolution
    return np.clip(np.round(d * SDF_UNITS), -127, 127).astype(np.int8)


def coverage(sdf, scale, edge=1.3):
    """What the host does: sample the field at `scale` x master size."""
    H, W = sdf.shape
    out = ndimage.zoom(sdf.astype(np.float32) / SDF_UNITS, scale, order=1, mode="nearest")
    return np.clip(0.5 + out * scale / edge, 0, 1)


def main(src, header, preview):
    font = ImageFont.truetype(FONT, EM)
    shapes = {}
    for ch in CANDIDATES:
        s = render_char(font, ch)
        if s is not None:
            shapes[ch] = s
    entries, blob, rows, report = [], bytearray(), [], []
    for f in sorted(glob.glob(os.path.join(src, "spritemap_*.raw"))):
        m = re.search(r"_(\d+)x(\d+)_s(\d+)\.raw$", f)
        w, h, s = map(int, m.groups())
        if h != 48:
            continue
        raw = np.frombuffer(open(f, "rb").read(), np.uint8).reshape(h, s)[:, :w]
        if raw.max() < 76:
            continue
        g = np.clip(raw.astype(np.float32) / 127.0, 0, 1)
        score, ch = identify(g, shapes)
        if ch is None or score < 0.72:
            report.append("%dx%d: not recognised (best %.2f) - left to the fallback" % (w, h, score))
            continue
        sdf = master(g, shapes[ch])
        entries.append((fnv1a(raw.tobytes()), w, h, len(blob), ch))
        blob.extend(sdf.tobytes())
        report.append("'%s' %dx%d score %.2f" % (ch, w, h, score))
        big = coverage(sdf, 2.5)
        old = np.asarray(Image.fromarray(raw).resize((big.shape[1], big.shape[0]), Image.BICUBIC)).astype(np.float32) / 127.0
        rows.append((np.clip(old, 0, 1), big))
    print("recognised: " + "".join(e[4] for e in entries))
    for r in report:
        if "not recognised" in r:
            print("  " + r)

    lines = []
    for i in range(0, len(rows), 10):
        chunk = rows[i:i + 10]
        top = np.concatenate([np.pad(r[0], ((0, 0), (0, 16))) for r in chunk], axis=1)
        bot = np.concatenate([np.pad(r[1], ((0, 0), (0, 16))) for r in chunk], axis=1)
        lines.append(np.concatenate([top, bot], axis=0))
    ww = max(l.shape[1] for l in lines)
    Image.fromarray((np.concatenate([np.pad(l, ((0, 0), (0, ww - l.shape[1]))) for l in lines], axis=0) * 255).astype(np.uint8)).save(preview)

    with open(header, "w") as f:
        f.write("/* Generated by tools/make_glyphs.py - the demo's letters redrawn from Arial (thinned,\n"
                "   fitted to the ink box of each original 48 pixel bitmap), as distance fields.\n"
                "   Field size is H7_GLYPH_M x the bitmap size, values in 1/H7_GLYPH_UNITS master pixels,\n"
                "   positive inside the letter. */\n")
        f.write("#define H7_GLYPH_M %d\n#define H7_GLYPH_UNITS %d\n\n" % (M, SDF_UNITS))
        f.write("static const struct { unsigned key; unsigned char w, h; unsigned offset; } h7_glyphs[%d] = {\n" % len(entries))
        for key, w, h, off, ch in entries:
            f.write("    {0x%08Xu, %d, %d, %d},   /* %s */\n" % (key, w, h, off, ch if ch != "\\" else "backslash"))
        f.write("};\n\nstatic const signed char h7_glyph_sdf[%d] = {\n" % len(blob))
        data = np.frombuffer(bytes(blob), np.int8)
        for i in range(0, len(data), 32):
            f.write(",".join(str(int(v)) for v in data[i:i + 32]) + ",\n")
        f.write("};\n")
    print("wrote %s: %d glyphs, %d bytes of distance fields" % (header, len(entries), len(blob)))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3])
