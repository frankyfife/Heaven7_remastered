// GPU ray tracer for the Heaven Seven engine.
//
// The engine's own tracer (0x401E46) shoots rays on an 8x8 pixel grid and
// interpolates in between.  This replaces it: the scene the engine has prepared
// for the frame (objects, lights, textures, camera) is read from its memory,
// handed to a pixel shader that traces every pixel (optionally several rays per
// pixel), and the result is copied into the engine's frame buffer.  Everything
// after that - particles, text, glow - is still the engine's.
//
// The formulas follow the engine function by function (see the addresses);
// they were first checked against the engine's pictures with tools/rt_proto.py.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>

#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

extern "C" void h7gpu_log(const char* text);      // h7host.c

namespace {

void Logf(const char* fmt, ...)
{
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnprintf(buf, sizeof buf - 1, fmt, ap);
    buf[sizeof buf - 1] = 0;
    va_end(ap);
    h7gpu_log(buf);
}

const int kMaxObj = 96, kMaxLight = 4, kMaxKids = 128, kMaxTex = 16;

// one object: 14 float4
struct GObj {
    float pos[3], type;          // type: see T_* in the shader
    float r0[3], mat;            // rotation rows, material bits
    float r1[3], r2sq;           // radius^2 (sphere 0x170, cylinder 0x178)
    float r2[3], nk;             // factor for the normal
    float uv[4];                 // 0xe0 0xe4 0xe8 0xec
    float col[3], tex;           // plain colour (RGB 0..255), texture slice or -1
    float amb[4];                // ambient RGB, weight of the secondary ray
    float specK, specN, bump, bumpK;
    float fog[3], fogK;
    float p[4];                  // per type
    float f8, lightMask, r164, kid0;
    float nrm[3], kidN;
    float w0[4];                 // water: 0x17c 0x184 0x188 0x18c
    float w1[2], shade, top;     // water: 0x190 0x194; surface kind; 1 = traced on its own
    DWORD cc, d0; float pad[2];  // list masks: an object is left out of another's ray list if its +0xcc meets the other's +0xd0
};

struct GLight { float pos[3], range; float col[3], k; DWORD d0; float pad[3]; };

struct Cb {
    float org[3], nObj;
    float e0[3], nLight;         // direction at the first column ...
    float ex[3], aa;             // ... minus last-first column
    float ey0[3], filter;        // first row
    float ey[3], roomY;          // last-first row
    float size[2], nKids, debug;
    float ambient[4];            // ctx+0xe0 (RGB, w)
    float bg[4];
    float gfog[3], gfogK;
    float cam[3][4];             // camera matrix rows (ctx+0xfc)
    GLight lights[kMaxLight];
    float kids[kMaxKids][4];
    GObj obj[kMaxObj];
};

const char kShader[] = R"hlsl(
#define MAXOBJ 96
#define INF 1073741824.0
#define T_PLANE 1
#define T_SPHERE 2
#define T_SPHERE_FAR 3
#define T_ROOM 4
#define T_SLAB 5
#define T_CYL 6
#define T_CYL_Y 7
#define T_FOGSPHERE 8
#define T_FOGCYL 9
#define T_GROUP_SEQ 10
#define T_GROUP_ALL 11

struct GObj {
    float4 pos_type, r0_mat, r1_r2, r2_nk, uv, col_tex, amb, spec, fog, p, misc, nrm_kidn, w0, w1, masks;
};
struct GLight { float4 pos_range, col_k, masks; };
cbuffer CB : register(b0) {
    float4 org_n, e0_nl, ex_aa, ey0_filter, ey_roomy, size_nk, ambient, bg, gfog;
    float4 cam[3];
    GLight lights[4];
    float4 kids[128];
    GObj obj[MAXOBJ];
};
Texture2DArray texCol : register(t0);
Texture2DArray texBump : register(t1);
SamplerState smpPoint : register(s0);
SamplerState smpLinear : register(s1);

float3 toLocal(int i, float3 v) { return float3(dot(v, float3(obj[i].r0_mat.x, obj[i].r1_r2.x, obj[i].r2_nk.x)),
                                                dot(v, float3(obj[i].r0_mat.y, obj[i].r1_r2.y, obj[i].r2_nk.y)),
                                                dot(v, float3(obj[i].r0_mat.z, obj[i].r1_r2.z, obj[i].r2_nk.z))); }
float3 toWorld(int i, float3 v) { return float3(dot(v, obj[i].r0_mat.xyz), dot(v, obj[i].r1_r2.xyz), dot(v, obj[i].r2_nk.xyz)); }
float3 planeN(int i) { return float3(obj[i].r0_mat.y, obj[i].r1_r2.y, obj[i].r2_nk.y); }

// one primitive, any ray (the engine's +0xa4 functions); returns INF for no hit
float hitPrim(int i, float3 o, float3 d, float tmax, out int axis)
{
    axis = 0;
    int type = (int)obj[i].pos_type.w;
    float3 pos = obj[i].pos_type.xyz;
    float t = INF;
    if (type == T_PLANE) {                                  // 0x406BDF
        float3 n = planeN(i);
        float s = -dot(o - pos, n);
        float den = dot(d, n);
        if (s < 0.0 && den != 0.0) t = s / den;
    } else if (type == T_SPHERE || type == T_SPHERE_FAR) {  // 0x407849 / 0x4078D7
        float3 oc = pos - o;
        float b = dot(d, oc);
        float disc = b * b - (dot(oc, oc) - obj[i].r1_r2.w);
        if (disc >= 0.0) {
            if (type == T_SPHERE) { if (b >= 0.0) t = b - sqrt(disc); }
            else t = b + sqrt(disc);
        }
    } else if (type == T_ROOM) {                            // 0x407057: we are inside a box
        float3 size = float3(obj[i].p.x, ey_roomy.w, obj[i].p.x);
        float3 tt = float3(d.x >= 0.0 ? size.x - o.x : -o.x, d.y >= 0.0 ? size.y - o.y : -o.y, d.z >= 0.0 ? size.z - o.z : -o.z) / d;
        if (abs(d.x) < 1e-20) tt.x = INF;
        if (abs(d.y) < 1e-20) tt.y = INF;
        if (abs(d.z) < 1e-20) tt.z = INF;
        if (tt.y < tt.x) { if (tt.y <= tt.z) { t = tt.y; axis = 1; } else { t = tt.z; axis = 2; } }
        else if (tt.x < tt.z) { t = tt.x; axis = 0; }
        else { t = tt.z; axis = 2; }
    } else if (type == T_SLAB) {                            // 0x406D55
        float3 n = planeN(i);
        float s = -dot(o - pos, n);
        float inv = 1.0 / dot(d, n);
        float t1 = (s + obj[i].p.x) * inv, t2 = (s - obj[i].p.x) * inv;
        if (t1 < 0.0) { if (t2 >= 0.0) t = t2; }
        else { t = t1; if (t2 >= 0.0 && t2 <= t1) t = t2; }
    } else if (type == T_CYL || type == T_CYL_Y) {          // 0x4072E3 / 0x4073AF
        float3 lo = o - pos, ld = d;
        if (type == T_CYL) { lo = toLocal(i, lo); ld = toLocal(i, d); }
        float a = dot(ld.xz, ld.xz), b = dot(ld.xz, lo.xz);
        float disc = b * b - a * (dot(lo.xz, lo.xz) - obj[i].r1_r2.w);
        if (disc >= 0.0 && a > 0.0) {
            float tc = (sqrt(disc) * obj[i].misc.x + b) / -a;
            float y = tc * ld.y + lo.y;
            if (y >= 0.0 && y < obj[i].p.x) t = tc;
        }
    }
    return (t >= 0.0 && t < tmax) ? t : INF;
}

// is the point inside? (the engine's +0xb0 functions, carry flag)
bool insidePrim(int i, float3 p)
{
    int type = (int)obj[i].pos_type.w;
    float3 r = p - obj[i].pos_type.xyz;
    if (type == T_PLANE) return dot(r, planeN(i)) < 0.0;
    if (type == T_SPHERE) return length(r) < obj[i].misc.z;
    if (type == T_SPHERE_FAR) return length(r) > obj[i].misc.z;
    if (type == T_SLAB) return (abs(dot(r, planeN(i))) < obj[i].p.x) != (obj[i].misc.x < 0.0);
    if (type == T_CYL || type == T_CYL_Y) {
        float3 l = toLocal(i, r);
        if (l.y >= 0.0 && l.y <= obj[i].p.x) return (length(l.xz) - obj[i].p.y) * obj[i].misc.x < 0.0;
        return obj[i].misc.x < 0.0;
    }
    return true;
}

)hlsl" R"hlsl(
// a top-level object (primitive or group); returns t, the primitive that was hit and the room face
float hitObj(int i, float3 o, float3 d, float tmax, out int prim, out int axis)
{
    prim = i;
    int type = (int)obj[i].pos_type.w;
    if (type < T_GROUP_SEQ) return hitPrim(i, o, d, tmax, axis);
    axis = 0;
    int k0 = (int)obj[i].misc.w, kn = (int)obj[i].nrm_kidn.w, ax;
    float limit = tmax - 1.0;
    if (type == T_GROUP_SEQ) {                              // 0x40AA5B: first body, cut by the others
        int first = (int)kids[k0].x;
        float t = hitPrim(first, o, d, limit, ax);
        if (t >= INF) return INF;
        prim = first;
        float3 p = o + d * t;
        [loop] for (int k = 1; k < kn; k++) {
            int c = (int)kids[k0 + k].x;
            if (insidePrim(c, p)) continue;
            t = hitPrim(c, o, d, limit, ax);
            if (t >= INF) return INF;
            prim = c;
            p = o + d * t;
            if (!insidePrim(first, p)) return INF;
        }
        return t;
    }
    float best = INF;                                       // 0x40A817: what all bodies have in common
    float lim = limit;
    [loop] for (int k = 0; k < kn; k++) {
        int c = (int)kids[k0 + k].x;
        float t = hitPrim(c, o, d, lim, ax);
        if (t >= INF) continue;
        float3 p = o + d * (t + 0.5);
        bool ok = true;
        [loop] for (int j = 0; j < kn; j++) {
            int cj = (int)kids[k0 + j].x;
            if (j != k && !insidePrim(cj, p)) ok = false;
        }
        if (ok) { best = t; lim = t; prim = c; }
    }
    return best;
}

// owner: +0xd0 mask of whoever sends the ray (a light, a reflecting object); objects whose +0xcc
// mask meets it are not in that sender's list (0x408699)
float traceScene(float3 o, float3 d, int skip, float tmax, uint owner, bool anyHit, out int prim, out int axis, out int top)
{
    float t = tmax;
    prim = -1; axis = 0; top = -1;
    int n = (int)org_n.w;
    [loop] for (int i = 0; i < n; i++) {
        if (obj[i].w1.w < 0.5 || i == skip) continue;
        if ((asuint(obj[i].masks.x) & owner) != 0) continue;
        int type = (int)obj[i].pos_type.w;
        if (type == T_FOGSPHERE || type == T_FOGCYL) continue;
        if (type == T_SPHERE) {                                 // same as hitPrim, only shorter
            float3 oc = obj[i].pos_type.xyz - o;
            float b = dot(d, oc);
            if (b < 0.0) continue;
            float disc = b * b - (dot(oc, oc) - obj[i].r1_r2.w);
            if (disc < 0.0) continue;
            float ts = b - sqrt(disc);
            if (ts >= 0.0 && ts < t) { t = ts; prim = i; axis = 0; top = i; if (anyHit) break; }
            continue;
        }
        int pr, ax;
        float ti = hitObj(i, o, d, t, pr, ax);
        if (ti < t) { t = ti; prim = pr; axis = ax; top = i; if (anyHit) break; }
    }
    return prim < 0 ? INF : t;
}

// How much of a light reaches a point (0..1).  With a light radius, plain spheres - most of
// what casts shadows in this demo - give a penumbra: the light is a disc, and the nearer the
// ray from its centre passes a sphere, the more of the disc that sphere covers.  This costs
// no more than one shadow ray.  Other bodies (planes, cylinders, cut bodies) block all or nothing.
float shadowVis(float3 lpos, float3 ld, float dist, uint owner, int self, float lightRadius)
{
    float vis = 1.0;
    float tmax = dist * 0.9995 - 0.5;
    int n = (int)org_n.w;
    [loop] for (int i = 0; i < n; i++) {
        if (obj[i].w1.w < 0.5 || (asuint(obj[i].masks.x) & owner) != 0) continue;
        int type = (int)obj[i].pos_type.w;
        if (type == T_FOGSPHERE || type == T_FOGCYL) continue;
        if (type == T_SPHERE && lightRadius > 0.0) {
            if (i == self) continue;
            float3 oc = obj[i].pos_type.xyz - lpos;
            float s = dot(oc, ld);
            if (s <= 0.0 || s >= dist) continue;
            float d = length(oc - ld * s) - obj[i].misc.z;
            float w = max(lightRadius * (1.0 - s / dist), 1e-3);
            vis *= smoothstep(-w, w, d);
            if (vis < 0.004) return 0.0;
        } else {
            int pr, ax;
            if (hitObj(i, lpos, ld, tmax, pr, ax) < INF) return 0.0;
        }
    }
    return vis;
}

// Ambient light is a constant in the engine.  This takes away the part of it that nearby
// spheres block (solid angle of the sphere, weighted by how squarely it faces the surface):
// a sphere darkens the ground it rests on, spheres in a heap darken each other.
float ambientShare(float3 p, float3 nrm, int self)
{
    float k = cam[1].w;
    if (k <= 0.0) return 1.0;
    float occ = 0.0;
    int n = (int)org_n.w;
    [loop] for (int i = 0; i < n; i++) {
        if (obj[i].w1.w < 0.5 || i == self || (int)obj[i].pos_type.w != T_SPHERE) continue;
        float3 v = obj[i].pos_type.xyz - p;
        float d2 = dot(v, v), r = obj[i].misc.z;
        if (d2 > r * r * 36.0) continue;
        occ += max(dot(nrm, v) * rsqrt(d2), 0.0) * min(r * r / d2, 1.0);
    }
    return 1.0 - k * saturate(occ);
}
float3 texel(float slice, float u, float v)
{
    float2 c = float2(v, u) / 32768.0;                      // row = u, column = v
    if (ey0_filter.w > 0.5) return texCol.SampleLevel(smpLinear, float3(c / 256.0, slice), 0).rgb * 255.0;
    return texCol.SampleLevel(smpPoint, float3((floor(c) + 0.5) / 256.0, slice), 0).rgb * 255.0;
}
float2 bumpTexel(float slice, float u, float v)
{
    float2 c = float2(v, u) / 32768.0;
    if (ey0_filter.w > 0.5) return texBump.SampleLevel(smpLinear, float3(c / 256.0, slice), 0).rg * 32767.0;
    return texBump.SampleLevel(smpPoint, float3((floor(c) + 0.5) / 256.0, slice), 0).rg * 32767.0;
}
float atan2e(float y, float x) { return (abs(x) + abs(y)) > 0.0 ? atan2(y, x) : 0.0; }

)hlsl" R"hlsl(
// normal and unlit colour (the engine's +0xac functions)
void surface(int i, float3 p, float3 d, int axis, int depth, out float3 n, out float3 col)
{
    GObj o = obj[i];
    int mat = (int)o.r0_mat.w, kind = (int)o.w1.z;
    float3 r = p - o.pos_type.xyz;
    col = o.col_tex.rgb;
    n = o.nrm_kidn.xyz;
    bool tex = (mat & 1) != 0 && o.col_tex.w >= 0.0;
    if (kind == 0 || kind == 2) {                           // plane 0x406E13, slab 0x406E96
        float3 l = toLocal(i, r);
        if (kind == 2 && o.misc.x * l.y < 0.0) n = -n;
        if ((mat & 0x801) != 0) {
            float u = l.x * o.uv.x + o.uv.z, v = l.z * o.uv.y + o.uv.w;
            if (tex) col = texel(o.col_tex.w, u, v);
            if ((mat & 0x800) != 0 && o.spec.z >= 0.0) {    // bump map 0x40A0E7
                float2 b = bumpTexel(o.spec.z, u, v) * o.spec.w;
                n = normalize(n + float3(o.r0_mat.x, o.r1_r2.x, o.r2_nk.x) * b.x + float3(o.r0_mat.z, o.r1_r2.z, o.r2_nk.z) * b.y);
            }
        }
    } else if (kind == 1) {                                 // water plane 0x40AD7A
        float3 l = toLocal(i, r);
        float2 q = l.xz, v1 = o.w0.zw - q, v2 = o.w1.xy - q;
        float r1 = length(v1) * 0.005, r2 = length(v2) * 0.005;
        float a1 = atan2e(v1.x, v1.y) + sin((o.w0.x + r1) * 0.0117);
        float a2 = atan2e(v2.x, v2.y) + sin((o.w0.y + r2) * 0.0097);
        float k = (sin((o.w0.x + r2) * 0.02) + 3.5) * 10000.0;
        if (o.col_tex.w >= 0.0) col = texel(o.col_tex.w, k * (sin(a2) * r2 + sin(a1) * r1), k * (cos(a2) * r2 + cos(a1) * r1));
    } else if (kind == 3) {                                 // sphere 0x40A196
        n = r * o.r2_nk.w;
        if ((mat & 0x801) != 0 && tex) {
            float3 l = toLocal(i, r);
            col = texel(o.col_tex.w, atan2e(l.x, l.z) * o.p.x + o.uv.z, atan2e(length(l.xz), l.y) * o.p.y + o.uv.w + 4194304.0);
        }
    } else if (kind == 4) {                                 // sphere 0x407AF7: texture by the normal
        n = r * o.r2_nk.w;
        float3 l = float3(dot(n, float3(cam[0].x, cam[1].x, cam[2].x)), dot(n, float3(cam[0].y, cam[1].y, cam[2].y)), 0.0);   // normal as the camera sees it
        if (o.col_tex.w >= 0.0) col = texel(o.col_tex.w, l.y * o.uv.x + o.uv.z, l.x * o.uv.y + o.uv.w);
    } else if (kind == 5) {                                 // room 0x4071A8
        n = 0;
        if (axis == 0) n.x = d.x >= 0.0 ? -1.0 : 1.0;
        else if (axis == 1) n.y = d.y >= 0.0 ? -1.0 : 1.0;
        else n.z = d.z >= 0.0 ? -1.0 : 1.0;
        if (depth < 2 && tex) {
            float3 q = p - o.p.y;
            col = texel(o.col_tex.w, atan2e(q.x, q.z) * o.p.z + o.uv.z, atan2e(length(q.xz), q.y) * o.uv.y + o.uv.w);
        }
    } else {                                                // cylinder 0x4075DE
        float3 l = toLocal(i, r);
        if ((mat & 0x801) != 0 && tex) col = texel(o.col_tex.w, atan2e(l.x, l.z) * o.p.z + o.uv.z, l.y * o.p.w + o.uv.w);
        n = toWorld(i, float3(l.x, 0.0, l.z) * o.r2_nk.w);
    }
}

)hlsl" R"hlsl(
// volumes along the ray (0x401B5C, blended at the end of 0x401BB4)
void fogStep(float t, float near, float far, float scale, float3 colour, inout float3 light, inout float3 spec, inout float weight)
{
    if (t < near) return;
    float len = max(min(t, far) - near, 0.0);
    float A = min(floor(len) * scale / 16.0, 32767.0) / 32768.0;
    spec = spec * (1.0 - A) + colour * 4.0 * A;
    light *= 1.0 - A;
    weight *= 1.0 - A;
}

void volumes(float3 o, float3 d, float t, inout float3 light, inout float3 spec, inout float weight)
{
    int n = (int)org_n.w;
    [loop] for (int i = 0; i < n; i++) {
        int type = (int)obj[i].pos_type.w;
        if (obj[i].w1.w < 0.5 || (type != T_FOGSPHERE && type != T_FOGCYL)) continue;
        float near, far;
        bool ok;
        if (type == T_FOGSPHERE) {                          // 0x407959
            float3 oc = obj[i].pos_type.xyz - o;
            float b = dot(d, oc);
            float disc = b * b - (dot(oc, oc) - obj[i].r1_r2.w);
            float s = sqrt(max(disc, 0.0));
            ok = b >= 0.0 && disc >= 0.0;
            near = b - s; far = b + s;
        } else {                                            // 0x40768C
            float3 lo = toLocal(i, o - obj[i].pos_type.xyz), ld = toLocal(i, d);
            float a = dot(ld.xz, ld.xz), b = dot(ld.xz, lo.xz);
            float disc = b * b - a * (dot(lo.xz, lo.xz) - obj[i].r1_r2.w);
            float s = sqrt(max(disc, 0.0));
            ok = disc >= 0.0 && a > 0.0;
            near = -(b + s) / max(a, 1e-30); far = (s - b) / max(a, 1e-30);
            if (obj[i].misc.x >= 0.0 && near * ld.y + lo.y < 0.0) ok = false;
        }
        if (ok && far >= 0.0) fogStep(t, max(near, 0.0), far, obj[i].fog.w, obj[i].fog.rgb, light, spec, weight);
    }
}

float3 radiance(float3 o, float3 d, out int primary)
{
    primary = -1;
    float3 acc = 0, thr = 1;
    int skip = -1;
    uint owner = 0;
    [loop] for (int depth = 0; depth < 4; depth++) {
        int prim, axis, top;
        float t = traceScene(o, d, skip, INF, owner, false, prim, axis, top);
        if (depth == 0) primary = prim;
        float3 light = 0, spec = 0, col = 0, n = 0;
        float weight = 1.0;
        int mat = 0;
        float3 p = o + d * t;
        if (prim < 0) {
            spec = bg.rgb * 4.0;
        } else {
            GObj ob = obj[prim];
            mat = (int)ob.r0_mat.w;
            surface(prim, p, d, axis, depth, n, col);
            float4 amb = ob.amb + ambient;
            light = amb.rgb * ambientShare(p, n, top);
            weight = (mat & 4) != 0 ? clamp(amb.w, 0.0, 255.0) / 256.0 : 1.0;
            int nl = (int)e0_nl.w, lmask = (int)ob.misc.y;
            [loop] for (int li = 0; li < nl; li++) {        // point lights 0x408412
                if ((lmask >> li) & 1) continue;
                float3 lv = p - lights[li].pos_range.xyz;
                float dist = length(lv);
                if (dist > lights[li].pos_range.w) continue;
                float3 ld = lv / dist;
                float ndl = -dot(n, ld);
                if (ndl < 0.0) continue;
                float vis = shadowVis(lights[li].pos_range.xyz, ld, dist, asuint(lights[li].masks.x), top, lights[li].pos_range.w * cam[0].w);
                if (size_nk.w > 0.5 && depth == 0) return float3(vis * 255.0, 0.0, (top + 1) * 16.0);   // diagnosis
                if (vis <= 0.0) continue;
                float att = vis * (lights[li].pos_range.w - dist) * lights[li].col_k.w;
                light += lights[li].col_k.rgb * (ndl * att);
                float s = -dot(d, ld + n * (2.0 * ndl));
                if (s >= 0.0) spec += lights[li].col_k.rgb * (att * (ob.spec.y < 0.5 ? 1.0 : pow(max(s, 1e-20), ob.spec.y)) * ob.spec.x);
            }
        }
        if (gfog.w > 0.0) fogStep(t, 0.0, 4194304.0, gfog.w, gfog.rgb, light, spec, weight);
        if (depth == 0) volumes(o, d, t, light, spec, weight);
        acc += thr * min(col * clamp(light, 0.0, 255.0) / 256.0 + clamp(spec, 0.0, 1023.0) / 4.0, 255.0);
        if (prim < 0 || (mat & 0xc) == 0) break;
        thr *= weight;
        if ((mat & 0x10) != 0) d = d - n * (2.0 * dot(n, d));
        o = p;
        owner = asuint(obj[top].masks.y);
        skip = (owner & 0x40) != 0 ? -1 : top;
    }
    return acc;
}

float4 VSMain(uint id : SV_VertexID) : SV_Position
{
    float2 p = float2((id << 1) & 2, id & 2);
    return float4(p * float2(2, -2) + float2(-1, 1), 0, 1);
}

float3 rayDir(float2 f) { return normalize(e0_nl.xyz + ex_aa.xyz * f.x + ey0_filter.xyz + ey_roomy.xyz * f.y); }

// pass 1: one ray through every pixel; alpha carries which object was hit
float4 PSFirst(float4 pos : SV_Position) : SV_Target
{
    int prim;
    float3 c = radiance(org_n.xyz, rayDir(floor(pos.xy) / size_nk.xy), prim);
    return float4(min(c, 255.0) / 255.0, (int)ex_aa.w > 1 ? (prim + 1) / 255.0 : 0.0);
}

// pass 2: where pass 1 shows an edge (another object next door, or a clear step in colour),
// the pixel is traced again with aa x aa rays; everywhere else pass 1 stands
Texture2D texFirst : register(t2);
float4 PSRefine(float4 pos : SV_Position) : SV_Target
{
    int2 p = (int2)pos.xy, last = (int2)size_nk.xy - 1;
    float4 c = texFirst.Load(int3(p, 0));
    float4 n0 = texFirst.Load(int3(max(p.x - 1, 0), p.y, 0)), n1 = texFirst.Load(int3(min(p.x + 1, last.x), p.y, 0));
    float4 n2 = texFirst.Load(int3(p.x, max(p.y - 1, 0), 0)), n3 = texFirst.Load(int3(p.x, min(p.y + 1, last.y), 0));
    float4 d = max(max(abs(n0 - c), abs(n1 - c)), max(abs(n2 - c), abs(n3 - c)));
    if (d.a < 0.002 && max(d.r, max(d.g, d.b)) < 0.045) return float4(c.rgb, 0);
    int aa = (int)ex_aa.w, prim;
    float3 sum = 0;
    float2 px = floor(pos.xy);
    [loop] for (int j = 0; j < aa; j++)
        [loop] for (int i = 0; i < aa; i++)
            sum += min(radiance(org_n.xyz, rayDir((px + (float2(i, j) + 0.5) / aa - 0.5) / size_nk.xy), prim), 255.0);
    return float4(sum / (aa * aa * 255.0), 0);
}

)hlsl" R"hlsl(
// ---- path tracing (video export, not real time) -------------------------------------------
// Many random rays per pixel, added up over several passes:
//  * every ray goes through another point of the pixel (smooth edges, finer textures),
//  * the shadow ray starts at a random point of the light's ball, so every body casts a
//    soft shadow, not only spheres,
//  * one ray into the half space above the surface: what it meets nearby takes away part
//    of the ambient light, and the light that falls on the point it meets comes back as
//    indirect light, coloured by that surface.
// Mirrors, transparency, fog and the lighting formula are the engine's, as above.
cbuffer PT : register(b1) {
    float4 ptA;      // seed (bits), samples in this pass, first sample, how many levels send a ray for indirect light
    float4 ptB;      // light radius / range, strength of the ambient shading, its reach, strength of the indirect light
    float4 ptC;      // denoiser: step in pixels
};
Texture2D texAcc : register(t3);
Texture2D texRatio : register(t4);
Texture2D texGuide : register(t5);
Texture2D texUn : register(t6);

uint hashU(uint x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16; return x; }
float rnd(inout uint s) { s = hashU(s + 0x9e3779b9u); return (s >> 8) * (1.0 / 16777216.0); }
float3 onSphere(inout uint s)
{
    float z = rnd(s) * 2.0 - 1.0, a = rnd(s) * 6.2831853, r = sqrt(max(1.0 - z * z, 0.0));
    return float3(r * cos(a), r * sin(a), z);
}

// lightU / specU: the same without shadows (what the denoiser divides by)
void directPT(float3 p, float3 n, float3 d, int prim, bool wantSpec, inout uint s, inout float3 light, inout float3 spec, inout float3 lightU, inout float3 specU)
{
    int nl = (int)e0_nl.w, lmask = (int)obj[prim].misc.y;
    float specK = obj[prim].spec.x, specN = obj[prim].spec.y;
    [loop] for (int li = 0; li < nl; li++) {
        if ((lmask >> li) & 1) continue;
        float range = lights[li].pos_range.w;
        float3 lv = p - lights[li].pos_range.xyz;
        float dist = length(lv);
        if (dist > range) continue;
        float3 ld = lv / dist;
        float ndl = -dot(n, ld);
        if (ndl < 0.0) continue;
        float3 lp = lights[li].pos_range.xyz + onSphere(s) * (range * ptB.x * pow(rnd(s), 1.0 / 3.0));
        float3 sv = p - lp;
        float sd = length(sv);
        int pr, ax, tp;
        float vis = traceScene(lp, sv / sd, -1, sd * 0.9995 - 0.5, asuint(lights[li].masks.x), true, pr, ax, tp) < INF ? 0.0 : 1.0;
        float att = (range - dist) * lights[li].col_k.w;
        float3 dl = lights[li].col_k.rgb * (ndl * att), ds = 0;
        if (wantSpec) {
            float sp = -dot(d, ld + n * (2.0 * ndl));
            if (sp >= 0.0) ds = lights[li].col_k.rgb * (att * (specN < 0.5 ? 1.0 : pow(max(sp, 1e-20), specN)) * specK);
        }
        light += dl * vis; spec += ds * vis;
        lightU += dl; specU += ds;
    }
}

float3 radiancePT(float3 o, float3 d, inout uint s, int giDepth, out float3 un, out float4 hit0, out int prim0)
{
    hit0 = float4(0, 0, 0, 40.0); prim0 = -1;
    float3 acc = 0, accU = 0, thr = 1;
    int skip = -1;
    uint owner = 0;
    [loop] for (int depth = 0; depth < 4; depth++) {
        int prim, axis, top;
        float t = traceScene(o, d, skip, INF, owner, false, prim, axis, top);
        float3 light = 0, spec = 0, lightU = 0, specU = 0, col = 0, n = 0;
        float weight = 1.0;
        int mat = 0;
        float3 p = o + d * t;
        if (prim < 0) {
            spec = specU = bg.rgb * 4.0;
        } else {
            mat = (int)obj[prim].r0_mat.w;
            surface(prim, p, d, axis, depth, n, col);
            if (depth == 0) { hit0 = float4(n, log2(max(t, 1.0))); prim0 = prim; }
            float4 amb = obj[prim].amb + ambient;
            weight = (mat & 4) != 0 ? clamp(amb.w, 0.0, 255.0) / 256.0 : 1.0;
            float occ = 0.0;
            float3 bounce = 0;
            if (depth < giDepth && (ptB.y > 0.0 || ptB.w > 0.0)) {
                float3 h = normalize(n + onSphere(s) * 0.999);             // cosine weighted
                float3 ho = p + n * 0.5;
                uint own = asuint(obj[top].masks.y);
                int pr, ax, tp;
                float th = traceScene(ho, h, (own & 0x40) != 0 ? -1 : top, INF, own, false, pr, ax, tp);
                if (th < INF) {
                    float f = saturate(1.0 - th / ptB.z);
                    occ = f * f;
                    if (ptB.w > 0.0) {
                        float3 q = ho + h * th, nq, cq, lq = 0, sq = 0, lu = 0, su = 0;
                        surface(pr, q, h, ax, depth + 1, nq, cq);
                        directPT(q, nq, h, pr, false, s, lq, sq, lu, su);
                        bounce = cq * min(lq, 255.0) / 255.0;
                    }
                }
            }
            light = amb.rgb * (1.0 - ptB.y * occ) + bounce * ptB.w;
            lightU = amb.rgb;
            directPT(p, n, d, prim, true, s, light, spec, lightU, specU);
        }
        float weightU = weight;
        if (gfog.w > 0.0) {
            fogStep(t, 0.0, 4194304.0, gfog.w, gfog.rgb, lightU, specU, weightU);
            fogStep(t, 0.0, 4194304.0, gfog.w, gfog.rgb, light, spec, weight);
        }
        if (depth == 0) {
            volumes(o, d, t, lightU, specU, weightU);
            volumes(o, d, t, light, spec, weight);
        }
        acc += thr * min(col * clamp(light, 0.0, 255.0) / 256.0 + clamp(spec, 0.0, 1023.0) / 4.0, 255.0);
        accU += thr * min(col * clamp(lightU, 0.0, 255.0) / 256.0 + clamp(specU, 0.0, 1023.0) / 4.0, 255.0);
        if (prim < 0 || (mat & 0xc) == 0) break;
        thr *= weight;
        if ((mat & 0x10) != 0) d = d - n * (2.0 * dot(n, d));
        o = p;
        owner = asuint(obj[top].masks.y);
        skip = (owner & 0x40) != 0 ? -1 : top;
    }
    un = accU;
    return acc;
}

// one pass: a few samples per pixel, added to the sum (rgb) and the count (a)
float4 PSPath(float4 pos : SV_Position) : SV_Target
{
    uint2 px = (uint2)pos.xy;
    uint base = hashU(px.x + hashU(px.y + hashU(asuint(ptA.x))));
    float2 rot = float2(hashU(base ^ 0x68bc21ebu) >> 8, hashU(base ^ 0x02e5be93u) >> 8) / 16777216.0;
    int n = (int)ptA.y, first = (int)ptA.z;
    float3 sum = 0;
    [loop] for (int k = 0; k < n; k++) {
        int si = first + k;
        uint s = base + (uint)si * 0x9E3779B1u;
        float2 j = frac(rot + (si + 0.5) * float2(0.7548776662, 0.5698402910));   // evenly spread over the pixel
        float3 un; float4 h0; int p0;
        sum += min(radiancePT(org_n.xyz, rayDir((float2(px) + j - 0.5) / size_nk.xy), s, (int)ptA.w, un, h0, p0), 255.0);
    }
    return float4(sum, n);
}

float4 PSResolve(float4 pos : SV_Position) : SV_Target
{
    float4 c = texAcc.Load(int3((int2)pos.xy, 0));
    return float4(c.rgb / (max(c.a, 1.0) * 255.0), 0);
}

)hlsl" R"hlsl(
// ---- path tracing in real time: few rays, then a denoiser ---------------------------------
// With a handful of rays per pixel, soft shadows and indirect light are grainy.  Texture,
// mirror images and edges are not: so every ray also computes the picture without shadows
// ("un"), which has no noise at all.  Only the ratio of the two - a smooth thing, how much
// darker or brighter the light makes this pixel - is smoothed over neighbouring pixels of the
// same surface, and multiplied back onto the clean picture.
#define RATIO_EPS 2.0
struct PtOut { float4 un : SV_Target0; float4 ratio : SV_Target1; float4 guide : SV_Target2; };

PtOut PSPathRT(float4 pos : SV_Position)
{
    uint2 px = (uint2)pos.xy;
    uint base = hashU(px.x + hashU(px.y + hashU(asuint(ptA.x))));
    float2 rot = float2(hashU(base ^ 0x68bc21ebu) >> 8, hashU(base ^ 0x02e5be93u) >> 8) / 16777216.0;
    int n = (int)ptA.y;
    float3 sum = 0, sumU = 0;
    float m1 = 0, m2 = 0;
    float4 guide = float4(0, 0, 0, 40.0);
    int prim = -1;
    [loop] for (int k = 0; k < n; k++) {
        uint s = base + (uint)k * 0x9E3779B1u;
        float2 j = k == 0 ? 0.5 : frac(rot + (k + 0.5) * float2(0.7548776662, 0.5698402910));   // the first through the middle
        float3 un; float4 h0; int p0;
        float3 c = min(radiancePT(org_n.xyz, rayDir((float2(px) + j - 0.5) / size_nk.xy), s, (int)ptA.w, un, h0, p0), 255.0);
        if (k == 0) { guide = h0; prim = p0; }
        un = min(un, 255.0);
        sum += c; sumU += un;
        float r = (dot(c, 1.0) + 3.0 * RATIO_EPS) / (dot(un, 1.0) + 3.0 * RATIO_EPS);
        m1 += r; m2 += r * r;
    }
    // guide: what the middle of the pixel shows; the denoiser only mixes pixels of one surface
    PtOut o;
    o.un = float4(sumU / (n * 255.0), prim + 1);
    o.ratio = float4((sum + n * RATIO_EPS) / (sumU + n * RATIO_EPS), n > 1 ? max(m2 / n - (m1 / n) * (m1 / n), 0.0) / (n - 1) : 0.25);
    o.guide = guide;
    return o;
}

// one step of the smoothing (a-trous wavelet, guided by surface, normal, depth and by how
// noisy the neighbourhood is; the last makes it leave alone what is not grainy)
float4 PSAtrous(float4 pos : SV_Position) : SV_Target
{
    static const float h[5] = {1.0 / 16, 1.0 / 4, 3.0 / 8, 1.0 / 4, 1.0 / 16};
    int2 p = (int2)pos.xy, last = (int2)size_nk.xy - 1;
    int step = (int)ptC.x;
    float4 c = texRatio.Load(int3(p, 0)), g = texGuide.Load(int3(p, 0));
    float id = texUn.Load(int3(p, 0)).a;
    float var = 0, vw = 0;
    [unroll] for (int vy = -1; vy <= 1; vy++)
        [unroll] for (int vx = -1; vx <= 1; vx++) {
            int2 q = clamp(p + int2(vx, vy), 0, last);
            float w = (2 - abs(vx)) * (2 - abs(vy));
            var += texRatio.Load(int3(q, 0)).a * w; vw += w;
        }
    float sd = sqrt(var / vw);
    float lum = dot(c.rgb, 1.0 / 3.0);
    float3 sum = 0;
    float vsum = 0, wsum = 0;
    [unroll] for (int y = -2; y <= 2; y++)
        [unroll] for (int x = -2; x <= 2; x++) {
            int2 q = p + int2(x, y) * step;
            if (q.x < 0 || q.y < 0 || q.x > last.x || q.y > last.y) continue;
            if (abs(texUn.Load(int3(q, 0)).a - id) > 0.5) continue;
            float4 gq = texGuide.Load(int3(q, 0));
            float w = h[x + 2] * h[y + 2];
            float nd = saturate(dot(g.xyz, gq.xyz));
            nd *= nd; nd *= nd; nd *= nd; nd *= nd;
            w *= id < 0.5 ? 1.0 : nd;
            w *= exp(-abs(g.w - gq.w) / (0.1 * step));
            float4 cq = texRatio.Load(int3(q, 0));
            w *= exp(-abs(dot(cq.rgb, 1.0 / 3.0) - lum) / (4.0 * sd + 0.004));
            sum += cq.rgb * w; vsum += cq.a * w * w; wsum += w;
        }
    if (wsum < 1e-6) return c;
    return float4(sum / wsum, vsum / (wsum * wsum));
}

float4 PSPtFinal(float4 pos : SV_Position) : SV_Target
{
    int3 p = int3((int2)pos.xy, 0);
    float3 un = texUn.Load(p).rgb * 255.0;
    return float4(saturate(((un + RATIO_EPS) * texRatio.Load(p).rgb - RATIO_EPS) / 255.0), 0);
}
)hlsl";

ID3D11Device* g_dev;
ID3D11DeviceContext* g_ctx;
ID3D11VertexShader* g_vs;
ID3D11PixelShader *g_psFirst, *g_psRefine;
ID3D11Buffer* g_cb;
ID3D11Texture2D *g_target, *g_first, *g_staging, *g_texCol, *g_texBump;
ID3D11RenderTargetView *g_rtv, *g_rtvFirst;
ID3D11ShaderResourceView *g_srvCol, *g_srvBump, *g_srvFirst;
ID3D11SamplerState *g_smpPoint, *g_smpLinear;
ID3D11RasterizerState* g_raster;
int g_w, g_h, g_state;           // state: 0 not tried, 1 ready, -1 failed
int g_aa = 1, g_filter = 1, g_debug = 0;
float g_soft = 0.0f, g_ao = 0.0f;   // light radius as a fraction of the light's range; strength of the ambient shading
// path tracing (video export): samples per pixel (0 = off), reach of the ambient shading as a
// fraction of the widest light's range, strength of the indirect light
int g_spp = 0;
float g_aoReach = 0.15f, g_gi = 0.5f;
ID3D11PixelShader *g_psPath, *g_psResolve;
ID3D11Buffer* g_cbPt;
ID3D11Texture2D* g_acc;
ID3D11RenderTargetView* g_rtvAcc;
ID3D11ShaderResourceView* g_srvAcc;
ID3D11BlendState* g_blendAdd;
// path tracing in real time: rays per pixel (0 = off), then the denoiser
int g_ptRt = 0;
bool g_ptAuto = false;                       // fewer rays where the scene is expensive
ID3D11PixelShader *g_psPathRt, *g_psAtrous, *g_psPtFinal;
ID3D11Texture2D* g_ptTex[4];                 // un, guide, ratio A, ratio B
ID3D11RenderTargetView* g_ptRtv[4];
ID3D11ShaderResourceView* g_ptSrv[4];
Cb g_data;

float F(const BYTE* o, int off) { float v; memcpy(&v, o + off, 4); return v; }
DWORD U(const BYTE* o, int off) { DWORD v; memcpy(&v, o + off, 4); return v; }
float W16(const BYTE* o, int off) { short v; memcpy(&v, o + off, 2); return (float)v; }
void Bgr(const BYTE* o, int off, float* rgb) { rgb[0] = W16(o, off + 4); rgb[1] = W16(o, off + 2); rgb[2] = W16(o, off); }

// The shader takes about 15 s to compile, and every worker process needs it: keep the
// compiled code next to the DLL, named after a hash of the source.
std::wstring CachePath(const char* entry)
{
    wchar_t path[MAX_PATH] = L"";
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)&CachePath, &self);
    GetModuleFileNameW(self, path, MAX_PATH);
    std::wstring p = path;
    const size_t slash = p.find_last_of(L"\\/");
    unsigned h = 0x811C9DC5u;
    for (size_t i = 0; i < sizeof kShader; i++) h = (h ^ (unsigned char)kShader[i]) * 0x01000193u;
    wchar_t name[64];
    swprintf(name, 64, L"h7rt_%hs_%08X.cso", entry, h);
    return (slash == std::wstring::npos ? L"" : p.substr(0, slash + 1)) + name;
}

bool CompileCached(const char* entry, const char* target, std::vector<BYTE>& code)
{
    const std::wstring path = CachePath(entry);
    // one process compiles, the others wait and then find the file
    struct Lock {
        HANDLE h = CreateMutexW(nullptr, FALSE, L"Local\\h7rt_shader_compile");
        Lock() { if (h) WaitForSingleObject(h, 240000); }
        ~Lock() { if (h) { ReleaseMutex(h); CloseHandle(h); } }
    } lock;
    if (FILE* f = _wfopen(path.c_str(), L"rb")) {
        fseek(f, 0, SEEK_END);
        const long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        code.resize(n > 0 ? n : 0);
        const bool ok = n > 0 && fread(code.data(), 1, n, f) == (size_t)n;
        fclose(f);
        if (ok) return true;
    }
    ID3DBlob *blob = nullptr, *msg = nullptr;
    if (FAILED(D3DCompile(kShader, sizeof kShader - 1, "h7rt", nullptr, nullptr, entry, target, D3DCOMPILE_OPTIMIZATION_LEVEL1, 0, &blob, &msg))) {
        Logf("gpu: shader %s failed: %s\n", entry, msg ? (const char*)msg->GetBufferPointer() : "?");
        return false;
    }
    code.assign((const BYTE*)blob->GetBufferPointer(), (const BYTE*)blob->GetBufferPointer() + blob->GetBufferSize());
    blob->Release();
    wchar_t tmp[MAX_PATH + 32];
    swprintf(tmp, MAX_PATH + 32, L"%s.%lu.tmp", path.c_str(), GetCurrentProcessId());
    if (FILE* f = _wfopen(tmp, L"wb")) {            // written under another name first: other workers start at the same time
        fwrite(code.data(), 1, code.size(), f);
        fclose(f);
        if (!MoveFileExW(tmp, path.c_str(), MOVEFILE_REPLACE_EXISTING)) DeleteFileW(tmp);
    }
    return true;
}

bool Init(int w, int h)
{
    D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0, got;
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, &level, 1, D3D11_SDK_VERSION, &g_dev, &got, &g_ctx))) {
        Logf("gpu: no Direct3D 11 device\n");
        return false;
    }
    std::vector<BYTE> vs, ps1, ps2;
    if (!CompileCached("VSMain", "vs_5_0", vs) || !CompileCached("PSFirst", "ps_5_0", ps1) || !CompileCached("PSRefine", "ps_5_0", ps2)) return false;
    g_dev->CreateVertexShader(vs.data(), vs.size(), nullptr, &g_vs);
    g_dev->CreatePixelShader(ps1.data(), ps1.size(), nullptr, &g_psFirst);
    g_dev->CreatePixelShader(ps2.data(), ps2.size(), nullptr, &g_psRefine);

    D3D11_BUFFER_DESC bd = {};
    bd.ByteWidth = (sizeof(Cb) + 15) & ~15u;
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    g_dev->CreateBuffer(&bd, nullptr, &g_cb);

    D3D11_TEXTURE2D_DESC td = {};
    td.Width = w; td.Height = h; td.MipLevels = td.ArraySize = 1;
    td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1;
    td.BindFlags = D3D11_BIND_RENDER_TARGET;
    g_dev->CreateTexture2D(&td, nullptr, &g_target);
    td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    g_dev->CreateTexture2D(&td, nullptr, &g_first);
    if (g_first) {
        g_dev->CreateRenderTargetView(g_first, nullptr, &g_rtvFirst);
        g_dev->CreateShaderResourceView(g_first, nullptr, &g_srvFirst);
    }
    td.BindFlags = 0; td.Usage = D3D11_USAGE_STAGING; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    g_dev->CreateTexture2D(&td, nullptr, &g_staging);
    if (g_target) g_dev->CreateRenderTargetView(g_target, nullptr, &g_rtv);

    D3D11_TEXTURE2D_DESC ad = {};
    ad.Width = ad.Height = 256; ad.MipLevels = 1; ad.ArraySize = kMaxTex;
    ad.Format = DXGI_FORMAT_B8G8R8X8_UNORM;
    ad.SampleDesc.Count = 1;
    ad.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    g_dev->CreateTexture2D(&ad, nullptr, &g_texCol);
    ad.Format = DXGI_FORMAT_R16G16_SNORM;
    g_dev->CreateTexture2D(&ad, nullptr, &g_texBump);
    if (g_texCol) g_dev->CreateShaderResourceView(g_texCol, nullptr, &g_srvCol);
    if (g_texBump) g_dev->CreateShaderResourceView(g_texBump, nullptr, &g_srvBump);

    D3D11_SAMPLER_DESC sd = {};
    sd.AddressU = sd.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    g_dev->CreateSamplerState(&sd, &g_smpPoint);
    sd.Filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
    g_dev->CreateSamplerState(&sd, &g_smpLinear);
    D3D11_RASTERIZER_DESC rd = {};
    rd.FillMode = D3D11_FILL_SOLID; rd.CullMode = D3D11_CULL_NONE; rd.DepthClipEnable = TRUE;
    g_dev->CreateRasterizerState(&rd, &g_raster);
    if (!g_vs || !g_psFirst || !g_psRefine || !g_cb || !g_rtv || !g_rtvFirst || !g_srvFirst || !g_staging || !g_srvCol || !g_srvBump || !g_smpPoint || !g_smpLinear || !g_raster) {
        Logf("gpu: resources could not be created\n");
        return false;
    }
    if (g_ptRt > 0) {
        std::vector<BYTE> a, b, c;
        if (!CompileCached("PSPathRT", "ps_5_0", a) || !CompileCached("PSAtrous", "ps_5_0", b) || !CompileCached("PSPtFinal", "ps_5_0", c)) return false;
        g_dev->CreatePixelShader(a.data(), a.size(), nullptr, &g_psPathRt);
        g_dev->CreatePixelShader(b.data(), b.size(), nullptr, &g_psAtrous);
        g_dev->CreatePixelShader(c.data(), c.size(), nullptr, &g_psPtFinal);
        D3D11_TEXTURE2D_DESC fd = {};
        fd.Width = w; fd.Height = h; fd.MipLevels = fd.ArraySize = 1;
        fd.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        fd.SampleDesc.Count = 1;
        fd.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        bool ok = g_psPathRt && g_psAtrous && g_psPtFinal;
        for (int i = 0; i < 4; i++) {
            g_dev->CreateTexture2D(&fd, nullptr, &g_ptTex[i]);
            if (g_ptTex[i]) {
                g_dev->CreateRenderTargetView(g_ptTex[i], nullptr, &g_ptRtv[i]);
                g_dev->CreateShaderResourceView(g_ptTex[i], nullptr, &g_ptSrv[i]);
            }
            ok = ok && g_ptRtv[i] && g_ptSrv[i];
        }
        if (!ok) { Logf("gpu: real-time path tracing resources could not be created\n"); return false; }
        Logf("gpu: path tracing in real time, %d rays per pixel\n", g_ptRt);
    }
    if (g_spp > 0 || g_ptRt > 0) {
        bd.ByteWidth = 48;
        g_dev->CreateBuffer(&bd, nullptr, &g_cbPt);
        if (!g_cbPt) return false;
    }
    if (g_spp > 0) {
        std::vector<BYTE> pp, pr;
        if (!CompileCached("PSPath", "ps_5_0", pp) || !CompileCached("PSResolve", "ps_5_0", pr)) return false;
        g_dev->CreatePixelShader(pp.data(), pp.size(), nullptr, &g_psPath);
        g_dev->CreatePixelShader(pr.data(), pr.size(), nullptr, &g_psResolve);
        D3D11_TEXTURE2D_DESC fd = {};
        fd.Width = w; fd.Height = h; fd.MipLevels = fd.ArraySize = 1;
        fd.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
        fd.SampleDesc.Count = 1;
        fd.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        g_dev->CreateTexture2D(&fd, nullptr, &g_acc);
        if (g_acc) {
            g_dev->CreateRenderTargetView(g_acc, nullptr, &g_rtvAcc);
            g_dev->CreateShaderResourceView(g_acc, nullptr, &g_srvAcc);
        }
        D3D11_BLEND_DESC bl = {};
        bl.RenderTarget[0].BlendEnable = TRUE;
        bl.RenderTarget[0].SrcBlend = bl.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
        bl.RenderTarget[0].SrcBlendAlpha = bl.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
        bl.RenderTarget[0].BlendOp = bl.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
        bl.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        g_dev->CreateBlendState(&bl, &g_blendAdd);
        if (!g_psPath || !g_psResolve || !g_cbPt || !g_rtvAcc || !g_srvAcc || !g_blendAdd) {
            Logf("gpu: path tracing resources could not be created\n");
            return false;
        }
        Logf("gpu: path tracing, %d samples per pixel, ambient reach %.2f, indirect light %.2f\n", g_spp, g_aoReach, g_gi);
    }
    g_w = w; g_h = h;
    Logf("gpu: ray tracer ready, %dx%d, %d ray(s) per pixel, texture filter %d, light radius %.3f, ambient shading %.2f\n", w, h, g_aa * g_aa, g_filter, g_soft, g_ao);
    return true;
}

struct Walk {
    const BYTE* list[kMaxObj];
    int n;
};

void Collect(const BYTE* o, Walk& w, int depth)
{
    for (int guard = 0; o && guard < 400; guard++) {
        if ((o[1] & 4) && w.n < kMaxObj) w.list[w.n++] = o;
        const BYTE* child;
        memcpy(&child, o + 8, 4);
        if (child && depth < 8) Collect(child, w, depth + 1);
        memcpy(&o, o + 4, 4);
    }
}

int TexSlice(DWORD* table, int& count, DWORD ptr)
{
    if (ptr < 0x10000u || IsBadReadPtr((const void*)(ULONG_PTR)ptr, 256 * 256 * 4)) return -1;
    for (int i = 0; i < count; i++) if (table[i] == ptr) return i;
    if (count >= kMaxTex) return -1;
    table[count] = ptr;
    return count++;
}

bool Build(const BYTE* ctx)
{
    Cb& c = g_data;
    memset(&c, 0, sizeof c);
    const int W = (int)U(ctx, 0x98), H = (int)U(ctx, 0x9c);
    const BYTE *cols, *rows, *root;
    memcpy(&cols, ctx + 0xc4, 4);
    memcpy(&rows, ctx + 0xc8, 4);
    memcpy(&root, ctx + 0x60, 4);
    if (!cols || !rows) return false;
    const float* c0 = (const float*)(cols + 0x10);
    const float* c1 = (const float*)(cols + (size_t)W * 0x200 + 0x10);
    const float* r0 = (const float*)(rows + 0x10);
    const float* r1 = (const float*)(rows + (size_t)H * 0x200 + 0x10);
    for (int i = 0; i < 3; i++) {
        c.org[i] = F(ctx, 0xf0 + i * 4);
        c.e0[i] = c0[i]; c.ex[i] = c1[i] - c0[i];
        c.ey0[i] = r0[i]; c.ey[i] = r1[i] - r0[i];
    }
    c.aa = (float)g_aa;
    c.filter = (float)g_filter;
    c.roomY = *(const float*)(ULONG_PTR)0x00429B6Bu;
    c.size[0] = (float)W; c.size[1] = (float)H;
    c.debug = (float)g_debug;
    Bgr(ctx, 0xe0, c.ambient); c.ambient[3] = W16(ctx, 0xe6);
    Bgr(ctx, 0xe8, c.bg);
    Bgr(ctx, 0x70, c.gfog); c.gfogK = (float)U(ctx, 0x6c);
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) c.cam[i][j] = F(ctx, 0xfc + (i * 3 + j) * 4);
    c.cam[0][3] = g_soft;
    c.cam[1][3] = g_ao;

    // lights: the engine's list at ctx+0x78, linked through +0xcc
    DWORD lightBit[kMaxLight] = {};
    int nl = 0;
    const BYTE* L;
    memcpy(&L, ctx + 0x78, 4);
    for (int guard = 0; L && guard < 16 && nl < kMaxLight; guard++) {
        if (U(L, 0xc0) == 0x00408412u) {
            GLight& g = c.lights[nl];
            for (int i = 0; i < 3; i++) g.pos[i] = F(L, 0x40 + i * 4);
            g.range = F(L, 0xb4);
            g.col[0] = F(L, 0xac); g.col[1] = F(L, 0xa8); g.col[2] = F(L, 0xa4);
            g.k = F(L, 0xb8);
            g.d0 = U(L, 0xd0);
            lightBit[nl++] = U(L, 0xa0);
        }
        memcpy(&L, L + 0xcc, 4);
    }
    c.nLight = (float)nl;

    Walk w = {};
    Collect(root, w, 0);
    DWORD texPtr[kMaxTex], bumpPtr[kMaxTex];
    int nTex = 0, nBump = 0, nKids = 0, n = 0;
    for (int k = 0; k < w.n; k++) {
        const BYTE* o = w.list[k];
        GObj& g = c.obj[n];
        const DWORD a8 = U(o, 0xa8), ac = U(o, 0xac), mat = U(o, 0x18);
        int type = 0;
        switch (a8) {
        case 0x00406C27: type = 1; break;
        case 0x00407A2D: type = 2; break;
        case 0x00407B6E: type = 3; break;
        case 0x004070C1: type = 4; break;
        case 0x00406D8D: type = 5; break;
        case 0x004074B1: type = 6; break;
        case 0x0040754A: type = 7; break;
        case 0x00407A8D: type = 8; break;
        case 0x0040768C: type = 9; break;
        case 0x0040A970: type = 10; break;
        case 0x0040A738: type = 11; break;
        }
        g.type = (float)type;                   // unknown kinds stay in the list (index = position) but are never hit
        for (int i = 0; i < 3; i++) {
            g.pos[i] = F(o, 0x40 + i * 4);
            g.r0[i] = F(o, 0x130 + i * 4); g.r1[i] = F(o, 0x13c + i * 4); g.r2[i] = F(o, 0x148 + i * 4);
            g.nrm[i] = F(o, 0x28 + i * 4);
        }
        g.mat = (float)(mat & 0x1fff);
        g.uv[0] = F(o, 0xe0); g.uv[1] = F(o, 0xe4); g.uv[2] = F(o, 0xe8); g.uv[3] = F(o, 0xec);
        Bgr(o, 0xf0, g.col);
        Bgr(o, 0x10c, g.amb); g.amb[3] = W16(o, 0x112);
        g.specK = F(o, 0x104); g.specN = (float)U(o, 0x108);
        Bgr(o, 0x114, g.fog); g.fogK = (float)U(o, 0x11c);
        g.f8 = F(o, 0xf8);
        g.r164 = F(o, 0x164);
        g.tex = g.bump = -1.0f;
        g.top = (type != 0 && !(mat & 0x20)) ? 1.0f : 0.0f;
        g.cc = U(o, 0xcc);
        g.d0 = U(o, 0xd0);
        DWORD mask = 0;
        for (int i = 0; i < nl; i++) if (U(o, 0xc4) & lightBit[i]) mask |= 1u << i;
        g.lightMask = (float)mask;
        int shade = 6;
        switch (ac) {
        case 0x00406E13: shade = 0; break;
        case 0x0040AD7A: shade = 1; break;
        case 0x00406E96: shade = 2; break;
        case 0x0040A196: shade = 3; break;
        case 0x00407AF7: shade = 4; break;
        case 0x004071A8: shade = 5; break;
        }
        g.shade = (float)shade;
        if (type >= 1 && type <= 7) {
            g.tex = (float)TexSlice(texPtr, nTex, U(o, 0x160));
            if (mat & 0x800) {
                const BYTE* node;
                memcpy(&node, o + 0x100, 4);
                if (node && !IsBadReadPtr(node, 0x40)) g.bump = (float)TexSlice(bumpPtr, nBump, U(node, 0x24));
                g.bumpK = F(o, 0x15c);
            }
        }
        if (type == 2 || type == 3 || type == 8) {
            g.r2sq = F(o, 0x170);
            g.nk = shade == 4 ? F(o, 0x168) : F(o, 0x16c);
            g.p[0] = F(o, 0x174); g.p[1] = F(o, 0x178);
        } else if (type == 4) {
            g.p[0] = F(o, 0x16c); g.p[1] = F(o, 0x178); g.p[2] = F(o, 0x17c);
        } else if (type == 5) {
            g.p[0] = F(o, 0x16c);
        } else if (type == 6 || type == 7 || type == 9) {
            g.r2sq = F(o, 0x178);
            g.nk = F(o, 0x174);
            g.p[0] = F(o, 0x16c); g.p[1] = F(o, 0x168); g.p[2] = F(o, 0x17c); g.p[3] = F(o, 0x180);
        }
        if (shade == 1) {
            g.w0[0] = F(o, 0x17c); g.w0[1] = F(o, 0x184); g.w0[2] = F(o, 0x188); g.w0[3] = F(o, 0x18c);
            g.w1[0] = F(o, 0x190); g.w1[1] = F(o, 0x194);
        }
        n++;
    }
    // groups: children by index
    for (int k = 0; k < n; k++) {
        GObj& g = c.obj[k];
        if (g.type < 10.0f) continue;
        const BYTE* o = w.list[k];
        g.kid0 = (float)nKids;
        int cnt = 0;
        for (int i = 0; i < 24 && nKids < kMaxKids; i++) {
            const DWORD child = U(o, 0x168 + i * 4);
            if (!child) break;
            int idx = -1;
            for (int j = 0; j < n; j++) if ((DWORD)(ULONG_PTR)w.list[j] == child) idx = j;
            if (idx < 0) { cnt = 0; break; }
            c.kids[nKids++][0] = (float)idx;
            cnt++;
        }
        g.kidN = (float)cnt;
        if (!cnt) g.top = 0.0f;
    }
    c.nObj = (float)n;
    c.nKids = (float)nKids;

    for (int i = 0; i < nTex; i++)
        g_ctx->UpdateSubresource(g_texCol, D3D11CalcSubresource(0, i, 1), nullptr, (const void*)(ULONG_PTR)texPtr[i], 256 * 4, 0);
    for (int i = 0; i < nBump; i++)
        g_ctx->UpdateSubresource(g_texBump, D3D11CalcSubresource(0, i, 1), nullptr, (const void*)(ULONG_PTR)bumpPtr[i], 256 * 4, 0);
    return true;
}

} // namespace

extern "C" void h7gpu_config(int aa, int filter)
{
    g_aa = aa < 1 ? 1 : aa > 4 ? 4 : aa;
    g_filter = filter ? 1 : 0;
    char v[8];
    g_debug = GetEnvironmentVariableA("H7_RT_DEBUG", v, sizeof v) ? atoi(v) : 0;
    char s[32];
    g_soft = GetEnvironmentVariableA("H7_RT_SOFT", s, sizeof s) ? (float)atof(s) : 0.0f;
    g_ao = GetEnvironmentVariableA("H7_RT_AO", s, sizeof s) ? (float)atof(s) : 0.0f;
    g_spp = GetEnvironmentVariableA("H7_RT_SPP", s, sizeof s) ? atoi(s) : 0;
    if (g_spp < 0) g_spp = 0;
    if (g_spp > 4096) g_spp = 4096;
    if (GetEnvironmentVariableA("H7_RT_AOREACH", s, sizeof s)) g_aoReach = (float)atof(s);
    if (GetEnvironmentVariableA("H7_RT_GI", s, sizeof s)) g_gi = (float)atof(s);
    g_ptRt = GetEnvironmentVariableA("H7_RT_PT", s, sizeof s) ? atoi(s) : 0;
    if (g_ptRt < 0 || g_spp > 0) g_ptRt = 0;
    if (g_ptRt > 64) g_ptRt = 64;
    g_ptAuto = GetEnvironmentVariableA("H7_RT_PT_AUTO", s, sizeof s) && atoi(s) != 0;
}

// Creates the device and the shaders ahead of the first frame (a worker does this before it
// reports ready, so the first frames are not late).
extern "C" int h7gpu_warmup(int w, int h)
{
    if (g_state == 0) g_state = Init(w, h) ? 1 : -1;
    return g_state > 0;
}

// Renders the frame the engine has prepared into its frame buffer.  Returns 0 if the
// GPU path is not available (the caller then lets the engine trace on the CPU).
extern "C" int h7gpu_trace(const BYTE* ctx)
{
    const int W = (int)U(ctx, 0x98), H = (int)U(ctx, 0x9c), pitch = (int)U(ctx, 0xa0);
    BYTE* dst;
    memcpy(&dst, ctx + 0xa4, 4);
    if (g_state == 0) g_state = Init(W, H) ? 1 : -1;
    if (g_state < 0 || W != g_w || H != g_h || !dst) return 0;
    LARGE_INTEGER t0, t1, t2, freq;
    QueryPerformanceCounter(&t0);
    if (!Build(ctx)) return 0;

    D3D11_MAPPED_SUBRESOURCE map;
    if (FAILED(g_ctx->Map(g_cb, 0, D3D11_MAP_WRITE_DISCARD, 0, &map))) return 0;
    memcpy(map.pData, &g_data, sizeof g_data);
    g_ctx->Unmap(g_cb, 0);

    D3D11_VIEWPORT vp = {0, 0, (float)W, (float)H, 0, 1};
    ID3D11ShaderResourceView* srv[2] = {g_srvCol, g_srvBump};
    ID3D11SamplerState* smp[2] = {g_smpPoint, g_smpLinear};
    const bool path = g_spp > 0, pathRt = g_ptRt > 0, refine = !path && !pathRt && g_aa > 1;
    float lightRange = 0;
    for (int i = 0; i < (int)g_data.nLight; i++) lightRange = lightRange > g_data.lights[i].range ? lightRange : g_data.lights[i].range;
    static unsigned frameNo;
    frameNo++;
    const unsigned seed = frameNo * 2654435761u ^ U((const BYTE*)g_data.org, 0) ^ (U((const BYTE*)g_data.org, 8) << 7);
    g_ctx->RSSetViewports(1, &vp);
    g_ctx->RSSetState(g_raster);
    g_ctx->IASetInputLayout(nullptr);
    g_ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    g_ctx->VSSetShader(g_vs, nullptr, 0);
    g_ctx->PSSetConstantBuffers(0, 1, &g_cb);
    g_ctx->PSSetShaderResources(0, 2, srv);
    g_ctx->PSSetSamplers(0, 2, smp);
    if (pathRt) {
        // Automatic: fewer rays where the scene is expensive, so the frame rate holds.  The estimate only looks
        // at the scene (bodies a ray has to be tested against, lights, mirrors) and the picture size,
        // so every worker process comes to the same number for the same frame.  Calibrated on an
        // RTX 5090: about 0.025 ms per ray and unit at 3840x2112, 10 ms to spend.
        double work = 0;
        bool mirrors = false;
        for (int i = 0; i < (int)g_data.nObj; i++) {
            const GObj& g = g_data.obj[i];
            if (((int)g.mat & 0xc) != 0) mirrors = true;
            if (g.top < 0.5f) continue;
            const int type = (int)g.type;
            work += type == 2 ? 1.0 : type == 10 ? 3.0 * g.kidN : type == 11 ? 2.0 * g.kidN * g.kidN : type == 8 || type == 9 ? 0.5 : 2.0;
        }
        work *= (1.0 + g_data.nLight) * (mirrors ? 2.0 : 1.0) * ((double)W * H / (3840.0 * 2112.0));
        int rays = g_ptAuto && work > 0 ? (int)(250.0 / work) : g_ptRt;
        rays = rays < 1 ? 1 : rays > g_ptRt ? g_ptRt : rays;
        static int lastRays;
        if (rays != lastRays) { Logf("gpu: path tracing with %d ray(s) per pixel (scene work %.0f)\n", rays, work); lastRays = rays; }
        float pt[12] = {0, (float)rays, 0, 1,
                        g_soft, lightRange > 0 ? g_ao : 0.0f, lightRange > 0 ? lightRange * g_aoReach : 1.0f, g_gi, 1, 0, 0, 0};
        memcpy(&pt[0], &seed, 4);
        ID3D11ShaderResourceView* none[3] = {};
        auto setPt = [&] {
            if (FAILED(g_ctx->Map(g_cbPt, 0, D3D11_MAP_WRITE_DISCARD, 0, &map))) return false;
            memcpy(map.pData, pt, sizeof pt);
            g_ctx->Unmap(g_cbPt, 0);
            return true;
        };
        if (!setPt()) return 0;
        ID3D11RenderTargetView* mrt[3] = {g_ptRtv[0], g_ptRtv[2], g_ptRtv[1]};      // un, ratio, guide
        g_ctx->OMSetRenderTargets(3, mrt, nullptr);
        g_ctx->PSSetShader(g_psPathRt, nullptr, 0);
        g_ctx->PSSetConstantBuffers(1, 1, &g_cbPt);
        g_ctx->Draw(3, 0);
        int cur = 2;                                                                // which texture holds the ratio
        g_ctx->PSSetShader(g_psAtrous, nullptr, 0);
        for (int step = 1; step <= 4; step *= 2) {
            pt[8] = (float)step;
            if (!setPt()) return 0;
            const int dst = cur == 2 ? 3 : 2;
            g_ctx->OMSetRenderTargets(1, &g_ptRtv[dst], nullptr);
            ID3D11ShaderResourceView* in[3] = {g_ptSrv[cur], g_ptSrv[1], g_ptSrv[0]};
            g_ctx->PSSetShaderResources(4, 3, in);
            g_ctx->Draw(3, 0);
            g_ctx->PSSetShaderResources(4, 3, none);
            cur = dst;
        }
        g_ctx->OMSetRenderTargets(1, &g_rtv, nullptr);
        ID3D11ShaderResourceView* in[3] = {g_ptSrv[cur], g_ptSrv[1], g_ptSrv[0]};
        g_ctx->PSSetShaderResources(4, 3, in);
        g_ctx->PSSetShader(g_psPtFinal, nullptr, 0);
        g_ctx->Draw(3, 0);
        g_ctx->PSSetShaderResources(4, 3, none);
    } else if (path) {
        // several short passes instead of one long draw call (the driver gives up on those)
        const float range = lightRange;
        const int per = (int)(16.0e6 / ((double)W * H)) < 1 ? 1 : (int)(16.0e6 / ((double)W * H));
        const float zero[4] = {};
        g_ctx->ClearRenderTargetView(g_rtvAcc, zero);
        g_ctx->OMSetRenderTargets(1, &g_rtvAcc, nullptr);
        g_ctx->OMSetBlendState(g_blendAdd, nullptr, 0xffffffffu);
        g_ctx->PSSetShader(g_psPath, nullptr, 0);
        g_ctx->PSSetConstantBuffers(1, 1, &g_cbPt);
        for (int first = 0; first < g_spp; first += per) {
            float pt[12] = {0, (float)(first + per > g_spp ? g_spp - first : per), (float)first, 4,
                            g_soft, range > 0 ? g_ao : 0.0f, range > 0 ? range * g_aoReach : 1.0f, g_gi, 0, 0, 0, 0};
            memcpy(&pt[0], &seed, 4);
            if (FAILED(g_ctx->Map(g_cbPt, 0, D3D11_MAP_WRITE_DISCARD, 0, &map))) return 0;
            memcpy(map.pData, pt, sizeof pt);
            g_ctx->Unmap(g_cbPt, 0);
            g_ctx->Draw(3, 0);
            g_ctx->Flush();
        }
        g_ctx->OMSetBlendState(nullptr, nullptr, 0xffffffffu);
        g_ctx->OMSetRenderTargets(1, &g_rtv, nullptr);
        g_ctx->PSSetShader(g_psResolve, nullptr, 0);
        g_ctx->PSSetShaderResources(3, 1, &g_srvAcc);
        g_ctx->Draw(3, 0);
        ID3D11ShaderResourceView* none = nullptr;
        g_ctx->PSSetShaderResources(3, 1, &none);
    } else {
        g_ctx->OMSetRenderTargets(1, refine ? &g_rtvFirst : &g_rtv, nullptr);
        g_ctx->PSSetShader(g_psFirst, nullptr, 0);
        g_ctx->Draw(3, 0);
    }
    if (refine) {
        g_ctx->OMSetRenderTargets(1, &g_rtv, nullptr);
        g_ctx->PSSetShader(g_psRefine, nullptr, 0);
        g_ctx->PSSetShaderResources(2, 1, &g_srvFirst);
        g_ctx->Draw(3, 0);
        ID3D11ShaderResourceView* none = nullptr;
        g_ctx->PSSetShaderResources(2, 1, &none);
    }
    g_ctx->CopyResource(g_staging, g_target);
    const HRESULT mapped = g_ctx->Map(g_staging, 0, D3D11_MAP_READ, 0, &map);
    QueryPerformanceCounter(&t1);
    if (FAILED(mapped)) {
        Logf("gpu: read-back failed (device lost?)\n");
        g_state = -1;
        return 0;
    }
    for (int y = 0; y < H; y++)
        memcpy(dst + (size_t)y * pitch, (const BYTE*)map.pData + (size_t)y * map.RowPitch, (size_t)W * 4);
    g_ctx->Unmap(g_staging, 0);
    QueryPerformanceCounter(&t2);
    QueryPerformanceFrequency(&freq);
    static double sumGpu, sumCopy;
    static int frames;
    sumGpu += (double)(t1.QuadPart - t0.QuadPart) * 1000.0 / freq.QuadPart;
    sumCopy += (double)(t2.QuadPart - t1.QuadPart) * 1000.0 / freq.QuadPart;
    if (++frames % 64 == 0) {
        int tops = 0;
        for (int i = 0; i < (int)g_data.nObj; i++) tops += g_data.obj[i].top > 0.5f;
        char kinds[160] = "";
        int cnt[12] = {};
        for (int i = 0; i < (int)g_data.nObj; i++) if (g_data.obj[i].top > 0.5f) cnt[(int)g_data.obj[i].type]++;
        for (int t = 1; t < 12; t++) if (cnt[t]) sprintf(kinds + strlen(kinds), " t%d:%d", t, cnt[t]);
        int refl = 0;
        for (int i = 0; i < (int)g_data.nObj; i++) refl += ((int)g_data.obj[i].mat & 0xc) != 0;
        Logf("gpu: last 64 frames: %.1f ms trace (incl. waiting for the GPU), %.1f ms copy; now %d objects, %d lights;%s kids %d mirrors %d\n", sumGpu / 64, sumCopy / 64, tops, (int)g_data.nLight, kinds, (int)g_data.nKids, refl);
        sumGpu = sumCopy = 0;
    }
    return 1;
}
