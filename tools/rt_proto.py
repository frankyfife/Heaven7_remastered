"""Reference re-implementation of the Heaven Seven ray tracer (numpy, per pixel).

Reads a scene exported by the host (bench run with H7_SCENEDUMP=1) and renders it
with the formulas recovered from the engine, one ray per pixel instead of the
engine's 8x8 grid.  Purpose: get the formulas right against the engine's own
frame before they are ported to a GPU shader.

Usage: py -3 rt_proto.py <scene.bin> <out.png> [engine frame.bmp]
"""
import struct
import sys

import numpy as np
from PIL import Image

PLANE, SPHERE, ROOM, FOGSPHERE, CYL, GROUP = 0x406C27, 0x407A2D, 0x4070C1, 0x407A8D, 0x40768C, 0x40AA5B
LIGHT_FN = 0x408412
BIG = 1e30


class Obj:
    def __init__(self, addr, depth, bump, raw):
        self.addr, self.depth, self.bump, self.raw = addr, depth, bump, raw
        self.flags = raw[1]
        self.fn = {o: self.u32(o) for o in (0xa0, 0xa4, 0xa8, 0xac, 0xb0, 0xb4, 0xc0)}
        self.pos = self.vec(0x40)
        self.m = np.array(struct.unpack_from("<9f", raw, 0x130), np.float64).reshape(3, 3)
        self.mat = self.u32(0x18)

    def u32(self, o): return struct.unpack_from("<I", self.raw, o)[0]
    def i32(self, o): return struct.unpack_from("<i", self.raw, o)[0]
    def f(self, o): return struct.unpack_from("<f", self.raw, o)[0]
    def vec(self, o): return np.array(struct.unpack_from("<3f", self.raw, o), np.float64)
    def words(self, o, n=4): return np.array(struct.unpack_from("<%dh" % n, self.raw, o), np.float64)


def load(path):
    d = open(path, "rb").read()
    assert d[:4] == b"H7SC"
    W, H, ctx_addr = struct.unpack_from("<3I", d, 4)
    p = 16
    ctx = d[p:p + 0x200]; p += 0x200
    edge = np.array(struct.unpack_from("<12f", d, p), np.float64).reshape(4, 3); p += 48
    n, = struct.unpack_from("<I", d, p); p += 4
    objs = []
    for _ in range(n):
        addr, depth, bump = struct.unpack_from("<IiI", d, p); p += 12
        objs.append(Obj(addr, depth, bump, d[p:p + 0x200])); p += 0x200
    nt, = struct.unpack_from("<I", d, p); p += 4
    tex, raw_tex = {}, {}
    for _ in range(nt):
        a, = struct.unpack_from("<I", d, p); p += 4
        raw_tex[a] = np.frombuffer(d, np.int16, 256 * 256 * 2, p).reshape(256, 256, 2).astype(np.float64)
        tex[a] = np.frombuffer(d, np.uint8, 256 * 256 * 4, p).reshape(256, 256, 4)[:, :, :3].astype(np.float64); p += 256 * 256 * 4
    ysize = struct.unpack_from("<f", d, p)[0] if p + 4 <= len(d) else 1e9
    for o in objs:
        o.bumpmap = raw_tex.get(o.bump)
    return W, H, ctx, edge, objs, tex, ysize


def dot(a, b): return (a * b).sum(axis=-1)


def hit_plane(o, org, d):
    n = o.m[:, 1]
    s = -dot(org - o.pos, n)
    den = dot(d, n)
    with np.errstate(divide="ignore", invalid="ignore"):
        t = s / den
    return np.where((s < 0) & (den != 0) & (t >= 0), t, BIG)


def hit_sphere(o, org, d):
    oc = o.pos - org
    b = dot(d, oc)
    disc = b * b - (dot(oc, oc) - o.f(0x170))
    t = b - np.sqrt(np.maximum(disc, 0))
    return np.where((b >= 0) & (disc >= 0) & (t >= 0), t, BIG)


def hit_room(o, org, d, ysize):
    size = np.array([o.f(0x16c), ysize, o.f(0x16c)])
    with np.errstate(divide="ignore", invalid="ignore"):
        t = np.where(d >= 0, size - org, -org) / d
    t = np.where(np.isfinite(t), t, BIG)
    axis = t.argmin(axis=-1)
    tm = t.min(axis=-1)
    return tm, axis


def trace(objs, org, d, ysize, skip=None):
    """Nearest solid hit: returns t, object index (-1 none), room axis."""
    t = np.full(d.shape[:-1], BIG)
    idx = np.full(d.shape[:-1], -1)
    axis = np.zeros(d.shape[:-1], int)
    for i, o in enumerate(objs):
        if not (o.flags & 4) or o is skip:
            continue
        a = None
        if o.fn[0xa8] == PLANE: ti = hit_plane(o, org, d)
        elif o.fn[0xa8] == SPHERE: ti = hit_sphere(o, org, d)
        elif o.fn[0xa8] == ROOM: ti, a = hit_room(o, org, d, ysize)
        else: continue
        m = ti < t
        t = np.where(m, ti, t)
        idx = np.where(m, i, idx)
        if a is not None: axis = np.where(m, a, axis)
    return t, idx, axis


def texel(tex, u, v):
    return tex[(np.round(u).astype(np.int64) >> 15) & 255, (np.round(v).astype(np.int64) >> 15) & 255]


def surface(o, p, d, axis, tex, depth=0):
    """Normal and unlit colour (0..255 BGR) at points p of object o."""
    plain = o.words(0xf0)[:3]
    col = np.broadcast_to(plain, p.shape).copy()
    textured = (o.mat & 0x801) != 0 and o.u32(0x160) in tex
    T = tex.get(o.u32(0x160))
    if o.fn[0xa8] == PLANE:
        n = np.broadcast_to(o.vec(0x28), p.shape).copy()
        if (o.mat & 0x801) and o.fn[0xac] == 0x406E13:
            loc = (p - o.pos) @ o.m                       # M^T (p - pos)
            u, v = loc[..., 0] * o.f(0xe0) + o.f(0xe8), loc[..., 2] * o.f(0xe4) + o.f(0xec)
            if (o.mat & 1) and T is not None:
                col = texel(T, u, v)
            if (o.mat & 0x800) and o.bumpmap is not None:
                b = texel(o.bumpmap, u, v) * o.f(0x15c)
                n = n + o.m[:, 0] * b[..., :1] + o.m[:, 2] * b[..., 1:]
                n /= np.linalg.norm(n, axis=-1, keepdims=True)
    elif o.fn[0xa8] == SPHERE:
        r = p - o.pos
        n = r * o.f(0x16c)
        if textured:
            loc = r @ o.m
            u = np.arctan2(loc[..., 0], loc[..., 2]) * o.f(0x174) + o.f(0xe8)
            v = np.arctan2(np.hypot(loc[..., 0], loc[..., 2]), loc[..., 1]) * o.f(0x178) + o.f(0xec) + 0x400000
            col = texel(T, u, v)
    else:                                                 # room: we look at the inside of a box
        n = np.zeros(p.shape)
        sign = np.where(np.take_along_axis(d, axis[..., None], -1)[..., 0] >= 0, -1.0, 1.0)
        np.put_along_axis(n, axis[..., None], sign[..., None], -1)
        if depth < 2 and (o.mat & 1) and T is not None:
            q = p - o.f(0x178)
            u = np.arctan2(q[..., 0], q[..., 2]) * o.f(0x17c) + o.f(0xe8)
            v = np.arctan2(np.hypot(q[..., 0], q[..., 2]), q[..., 1]) * o.f(0xe4) + o.f(0xec)
            col = texel(T, u, v)
    return n, col


def fog_intervals(objs, org, d):
    """Volumes along the rays: list of (enter, exit, scale, colour words)."""
    out = []
    for o in objs:
        if not (o.flags & 4):
            continue
        if o.fn[0xa8] == FOGSPHERE:
            oc = o.pos - org
            b = dot(d, oc)
            disc = b * b - (dot(oc, oc) - o.f(0x170))
            s = np.sqrt(np.maximum(disc, 0))
            ok = (b >= 0) & (disc >= 0)
            near, far = b - s, b + s
        elif o.fn[0xa8] == CYL:
            lo, ld = (org - o.pos) @ o.m, d @ o.m
            a = ld[..., 0] ** 2 + ld[..., 2] ** 2
            b = ld[..., 0] * lo[..., 0] + ld[..., 2] * lo[..., 2]
            c = lo[..., 0] ** 2 + lo[..., 2] ** 2 - o.f(0x178)
            disc = b * b - a * c
            s = np.sqrt(np.maximum(disc, 0))
            with np.errstate(divide="ignore", invalid="ignore"):
                near, far = -(b + s) / a, (s - b) / a
            ok = (disc >= 0) & (a > 0)
            if o.i32(0xf8) >= 0:
                ok &= (near * ld[..., 1] + lo[..., 1]) >= 0
        else:
            continue
        ok &= far >= 0
        out.append((np.where(ok, np.maximum(near, 0), BIG), np.where(ok, far, -BIG), float(o.u32(0x11c)), o.words(0x114)[:3]))
    return out


class Scene:
    def __init__(self, path):
        self.W, self.H, self.ctx, self.edge, self.objs, self.tex, self.ysize = load(path)
        self.lights = [o for o in self.objs if o.fn[0xc0] == LIGHT_FN]
        self.org = np.array(struct.unpack_from("<3f", self.ctx, 0xf0), np.float64)

    def cw(self, o): return np.array(struct.unpack_from("<4h", self.ctx, o), np.float64)
    def cu(self, o): return struct.unpack_from("<I", self.ctx, o)[0]

    def shade(self, org, d, depth=0, skip=None):
        """Colour (BGR 0..255) seen along rays org + t d; org is one point or one per ray."""
        N = d.shape[0]
        org = np.broadcast_to(org, d.shape)
        t = np.full(N, BIG); idx = np.full(N, -1); axis = np.zeros(N, int)
        for i, o in enumerate(self.objs):
            if not (o.flags & 4):
                continue
            a = None
            if o.fn[0xa8] == PLANE: ti = hit_plane(o, org, d)
            elif o.fn[0xa8] == SPHERE: ti = hit_sphere(o, org, d)
            elif o.fn[0xa8] == ROOM: ti, a = hit_room(o, org, d, self.ysize)
            else: continue
            if skip is not None:
                ti = np.where(skip == i, BIG, ti)
            m = ti < t
            t = np.where(m, ti, t); idx = np.where(m, i, idx)
            if a is not None: axis = np.where(m, a, axis)
        light = np.zeros((N, 3)); spec = np.zeros((N, 3)); base = np.zeros((N, 3)); child = np.zeros((N, 3))
        miss = idx < 0
        spec[miss] = self.cw(0xe8)[:3] * 4.0
        for i, o in enumerate(self.objs):
            m = idx == i
            if not m.any():
                continue
            dm = d[m]
            p = org[m] + dm * t[m][:, None]
            n, col = surface(o, p, dm, axis[m], self.tex, depth)
            amb = o.words(0x10c) + self.cw(0xe0)
            lt = np.broadcast_to(amb[:3], p.shape).copy()
            sp = np.zeros(p.shape)
            ch = np.zeros(p.shape)
            if (o.mat & 0xc) and depth < 3:
                if o.mat & 0x10:
                    d2 = dm - n * (2 * dot(n, dm))[:, None]
                else:
                    d2 = dm
                c2 = self.shade(p, d2, depth + 1, skip=None if o.fn[0xa8] == ROOM else np.full(len(p), i))
                ch = c2 * (np.clip(amb[3], 0, 255) / 256.0) if (o.mat & 4) else c2
            for L in self.lights:
                if o.u32(0xc4) & L.u32(0xa0):
                    continue
                lv = p - L.pos
                dist = np.linalg.norm(lv, axis=-1)
                rng = L.f(0xb4)
                att = (rng - dist) * L.f(0xb8)
                ld = lv / dist[:, None]
                ndl = -dot(n, ld)
                lit = (dist <= rng) & (ndl >= 0)
                if lit.any():
                    ts, _, _ = trace(self.objs, L.pos, ld, self.ysize, skip=o)
                    lit &= ~(ts < dist * (1 - 1e-4))
                colr = np.array([L.f(0xa4), L.f(0xa8), L.f(0xac)])
                lt += np.where(lit, ndl * att, 0)[:, None] * colr
                s = -dot(dm, ld + n * (2 * ndl)[:, None])
                e = o.u32(0x108)
                pw = np.where(s > 0, s, 0) ** e if e else np.ones_like(s)
                sp += np.where(lit & (s >= 0), att * pw * o.f(0x104), 0)[:, None] * colr
            light[m], spec[m], base[m], child[m] = np.clip(lt, 0, 32767), np.clip(sp, 0, 1023), col, ch
        if True:
            vols = fog_intervals(self.objs, org, d) if depth == 0 else []
            gs = self.cu(0x6c)
            if gs:
                vols.insert(0, (np.zeros(N), np.full(N, float(0x400000)), float(gs), self.cw(0x70)[:3]))
            for near, far, scale, colour in vols:
                length = np.minimum(t, far) - near
                A = np.clip(np.floor(np.maximum(length, 0)) * scale / 16.0, 0, 32767) / 32768.0
                A = np.where(t >= near, A, 0)[:, None]
                spec = spec * (1 - A) + colour * 4.0 * A
                light = light * (1 - A)
                child = child * (1 - A)
        return np.clip(base * np.clip(light, 0, 255) / 256.0 + child + spec / 4.0, 0, 255)


def render(path):
    sc = Scene(path)
    W, H, edge = sc.W, sc.H, sc.edge
    x = (np.arange(W) / W)[None, :, None]
    y = (np.arange(H) / H)[:, None, None]
    d = edge[0] + (edge[1] - edge[0]) * x + edge[2] + (edge[3] - edge[2]) * y
    d /= np.linalg.norm(d, axis=-1, keepdims=True)
    img = sc.shade(sc.org, d.reshape(-1, 3)).reshape(H, W, 3)
    return img[:, :, ::-1].astype(np.uint8), sc


if __name__ == "__main__":
    img, sc = render(sys.argv[1])
    out = Image.fromarray(img)
    if len(sys.argv) > 3:
        ref = Image.open(sys.argv[3]).convert("RGB")
        both = Image.new("RGB", (ref.width, ref.height * 2))
        both.paste(ref, (0, 0)); both.paste(out, (0, ref.height))
        a, b = np.asarray(ref).astype(int), img.astype(int)
        print("mean abs difference %.1f, pixels within 16: %.1f %%" % (np.abs(a - b).mean(), 100 * (np.abs(a - b).max(axis=2) <= 16).mean()))
        out = both
    out.save(sys.argv[2])
    for o in sc.objs:
        if o.flags & 4:
            print("obj %08X fn %06X mat %04X amb %s col %s fog %s/%d spec %.2f^%d" % (o.addr, o.fn[0xa8], o.mat, o.words(0x10c).astype(int), o.words(0xf0).astype(int),
                  o.words(0x114).astype(int), o.u32(0x11c), o.f(0x104), o.u32(0x108)))
    print("ctx amb %s bg %s fog %d %s  ysize %.1f" % (sc.cw(0xe0).astype(int), sc.cw(0xe8).astype(int), sc.cu(0x6c), sc.cw(0x70).astype(int), sc.ysize))