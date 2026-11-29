# Notes on the Heaven Seven engine

What was found out about the original program (`HEAVEN7W.EXE`, final version, 65536 bytes) while
building the remaster. Addresses refer to the unpacked image. The notes were written during the
work and are not complete; where the GPU tracer differs from the engine, it says so at the end.

## Tools

- `re/unpack_upx.py`, `re/rebuild_pe.py`: unpack the executable.
- `re/dis.py <from> <to>`: prints the linear disassembly of an address range from `re/out/full_disasm.txt`.
- `re/ghidra/DecompAt.java`: Ghidra headless script that decompiles given addresses
  (`analyzeHeadless <project dir> h7 -process -noanalysis -scriptPath re/ghidra -postScript DecompAt.java <out.c> <hex addresses...>`).
  Results are in `re/out/rt_decomp*.c`.
- `tools/rt_proto.py`: a small reference ray tracer in numpy that reads scene dumps written by the
  host DLL (`H7_SCENEDUMP=1`); the GPU shader was checked against it and against the engine's pictures.

## Ray tracer

Registers: `ebp` = context, `esi` = object, `edi` = ray (origin +0, direction +0xc, t +0x18, hit
object +0x1c, hit point +0x20, normal +0x2c, fog intervals from +0x44 in 0x18-byte records),
`ebx` = precompute block or shade record.

The engine traces on an 8x8 pixel grid with adaptive subdivision and interpolates 0x20-byte shade
records in between; the pixel combine is at `0x4026AB`.

**Object (0x200 bytes):** position +0x40; rotation 3x3 at +0x130..+0x150 (plane normal = +0x134,
+0x140, +0x14c); material flags +0x18 (0x1 textured, 0x4/0x8 secondary ray, 0x10 reflect instead
of pass straight on, 0x20 body of a group and not traced on its own, 0x800 bump map); uv scale and
offset +0xe0..+0xec; plain colour +0xf0; ambient +0x10c; specular strength +0x104, exponent +0x108;
texture pixels +0x160 (256x256 BGRX); candidate list for secondary rays +0x120; light exclusion
mask +0xc4; list masks +0xcc / +0xd0.

**Function slots:** +0xa0 per-origin precompute, +0xa4 intersect any ray, +0xa8 intersect a
primary ray using the precompute, +0xac surface (normal, uv), +0xb0 inside test (carry flag),
+0xc0 (lights) add light.

**Primitives** (any-ray hit / primary hit / surface):

| Kind | Functions | Notes |
|---|---|---|
| plane | 406BDF / 406C27 / 406E13 | water-like animated uv: 40AD7A |
| slab (two planes) | 406D55 / 406D8D / 406E96 | half thickness +0x16c |
| inside of a room | 407057 / 4070C1 / 4071A8 | half size +0x16c, height is the global at 0x429B6B |
| cylinder | 4072E3 / 4074B1, 4073AF / 40754A / 4075DE | local y is the axis, radius^2 +0x178 |
| sphere | 407849 / 407A2D / 40A196 | r^2 +0x170, r +0x164; 407AF7 takes the texture from the normal in camera space |
| sphere seen from inside | 4078D7 / 407B6E | inside test 4077C3 |
| fog sphere, fog cylinder | 407959 / 407A8D, 40768C | report entry and exit to 401B5C |
| group, sequential cut | 40AA5B / 40A970 | bodies listed at +0x168 |
| group, common volume | 40A817 / 40A738 | bodies listed at +0x168 |

**Shading (0x401BB4):** no hit gives the background colour (context +0xe8). Otherwise the light
sum starts at object ambient + context ambient (+0xe0); the surface function is called; with
material flags 0xc and depth below 3 a secondary ray is sent (reflected if 0x10); then the lights
(list at context +0x78, linked through +0xcc). Point light 0x408412: position +0x40, range +0xb4,
falloff (range - distance) * [+0xb8], colour +0xa4..+0xac, shadow test, diffuse N.L, specular
(R.V)^n. Finally fog intervals are blended.

**Ray lists:** an object is left out of a sender's list when its +0xcc mask meets the sender's
+0xd0 mask (0x408699); sender bit 0x40 means it may hit itself (the room).

**Camera:** position at context +0xf0, 3x3 matrix at +0xfc; the direction of a pixel is
normalize(column[x] + row[y]) with tables at context +0xc4 / +0xc8 (0x200-byte entries, vector at +0x10).

## Where the GPU tracer differs from the engine

- Every pixel is traced; the engine interpolates over its grid. Small bright reflections are
  therefore sharp where the original smears them.
- In the sea scene (about 130-140 s) the GPU version shows a sphere's shadow on the water that the
  engine does not; its light lists are culled in a way that was not reproduced.
- At 640x352 over 84 frames spread across the intro, the mean absolute difference between the two
  is 2.2 of 255.
