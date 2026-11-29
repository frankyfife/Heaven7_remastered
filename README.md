# Heaven Seven, remastered

A modern player for **Heaven Seven**, the 64k intro by **Exceed** that won the 64k competition at
Mekka & Symposium 2000. The original program still does the work: its code runs unchanged and
drives every scene, camera move and line of text. Around it sits a new host that lets it render
at today's resolutions, replaces its ray tracer with one on the graphics card, and plays it back
in sync with the soundtrack.

This is a fan project. It is not affiliated with Exceed.

## Credits

All credit for Heaven Seven belongs to its authors:

**Exceed**: Shaman, Warpig, Picard, Stephen

Nothing in this repository would exist without their work. The remaster adds no content of its
own; it only tries to show theirs on current hardware.

## Why

I have carried this intro from PC to PC ever since I got my first own computer in 2002. To this
day I find it beautiful, and more than a technical showpiece: it is a piece of art that asks a
quiet question instead of showing off. On a modern machine the original runs in a small window
at a fixed low resolution, with a ray tracer that samples an 8x8 pixel grid. I wanted to see it
the way I remember it feeling: sharp, full screen, with a sound that carries. I also wanted to
keep it faithful, so every improvement here is meant to be subtle, and the original picture and
the original sound stay selectable in the launcher.

## AI disclaimer

The code in this repository (host DLL, player, tools, reverse-engineering scripts, this text)
was written by an AI assistant (Claude, by Anthropic) under my direction. I decided what should
be built and judged picture and sound; I did not write or review the code line by line. Expect
mistakes. The automated tests ran without a window, on a single machine. There is no warranty of
any kind.

## What it does

- **Launcher** with settings for display, render resolution, frame rate, ray tracing, shadows,
  anti-aliasing, texture smoothing, glow, HDR, worker processes and sound.
- **Any resolution** in the intro's own 20:11 format, from the original size up to 5120x2816.
- **GPU ray tracer** (Direct3D 11 pixel shader) in place of the engine's CPU tracer: every pixel
  is traced, edges with several rays, textures are filtered. The engine's own tracer remains
  selectable.
- **Soft shadows and contact shadows**, optional.
- **Path tracing in real time**, optional: a few random rays per pixel plus a denoiser, with an
  automatic mode that lowers the ray count in expensive scenes.
- **Sharper text**: the letters are redrawn at the render resolution instead of scaled up.
- **HDR output** when Windows is in HDR mode, optional.
- **Sound**: the original soundtrack, or a version with more punch and a slightly wider stereo
  image. The bass and the overall balance are left alone.
- **Video export** with path tracing at many rays per pixel (not real time), through ffmpeg.

Particles, text and glow are still computed by the original engine on the CPU. Because that is
slow at high resolutions, the player starts several engine processes that render frames in
parallel.

## Download and run

Get the zip from the [releases page](../../releases), unpack it anywhere and start
`Heaven7Remaster.exe`. The original intro is included. Esc quits, Space pauses.

On first start the player unpacks the original program into `remaster\h7engine.exe` and records
its soundtrack once (about 15 seconds).

Requirements: Windows 10 or 11 (64 bit) and a graphics card with Direct3D 11 (feature level 11.0).

## Technical notes

### What it was tested on

One machine only:

| | |
|---|---|
| CPU | AMD Ryzen 9 9950X (16 cores) |
| GPU | NVIDIA GeForce RTX 5090 |
| OS | Windows 11 Pro |
| Target | 3840x2112 render resolution at 60 frames per second, 16 worker processes |

On this machine the default settings hold 60 frames per second at 4K over the whole intro, with
little headroom in the heaviest section (about 96 to 110 seconds).

It has **not** been tested on AMD or Intel graphics, on laptops, or on anything slower.

### On weaker systems

- **The CPU is the first limit.** Particles, text and glow cost roughly 0.1 to 0.2 seconds of CPU
  time per 4K frame in the heavy scenes, which is why 16 cores are busy at 4K/60. With fewer
  cores, lower the render resolution (1920x1056 needs about a quarter of the work) or halve the
  frame rate. If the player cannot keep up it shows frames twice rather than losing sync.
- **Worker processes:** "Automatic" uses one per physical core. More than that does not help.
- **GPU:** the tracer tests every ray against every object, there is no acceleration structure.
  The scene with 73 spheres (from about 100 seconds) is the expensive one. On mid-range cards use
  "GPU, 1 ray per pixel" and 1080p or 1440p.
- **Path tracing:** the automatic mode is calibrated on the RTX 5090. On slower cards it will
  choose too many rays; use the standard GPU modes there, or the fixed 2-ray mode at a lower
  resolution. The fixed modes do not adapt and are useful as a benchmark.
- **If the GPU tracer cannot start** (no Direct3D 11, shader fails to compile), the engine's own
  CPU tracer is used instead. Details are in `remaster\cache\worker0.log`.

### AMD and Intel graphics

The shaders use plain Direct3D 11 / HLSL shader model 5.0 and nothing vendor specific, so they
should work, but this is untested. Things that may differ:

- **Shader compilation:** after an update or on a new machine the first start compiles the
  shaders, which can take a minute. The results are cached next to `h7host.dll`.
- **Several graphics adapters** (laptops, or an integrated plus a dedicated card): the engine
  processes use the system's default adapter. If that is the slow one, assign the fast one to
  both `Heaven7Remaster.exe` and `remaster\h7engine.exe` in the Windows graphics settings.
- **Integrated graphics:** expect the original resolution or 1080p at best; the CPU tracer
  ("Original engine") may be the better choice.

### Other things worth knowing

- **Antivirus:** the player unpacks the original (packed) executable and redirects its system
  calls to `h7host.dll`. Some scanners dislike that pattern.
- **HDR** only takes effect when HDR is switched on in the Windows display settings. The picture
  is still rendered in 8 bit; highlights are expanded afterwards.
- **Video export** needs `ffmpeg.exe` in the PATH:
  `Heaven7Remaster.exe --export out.mkv [--w 3840] [--fps 60] [--spp 256]`.
  Progress is written to `remaster\cache\export_progress.txt`.
- **Known differences from the original** are listed in [docs/engine-notes.md](docs/engine-notes.md).

## Building

Visual Studio 2022 Build Tools with the x86 and x64 C++ toolsets (the batch files expect the
default install path):

```
host\build.bat      32 bit host DLL  -> build\run\h7host.dll
player\build.bat    64 bit player    -> build\dist\Heaven7Remaster.exe
```

Put `Heaven7Remaster.exe` next to `HEAVEN7W.EXE` and `h7host.dll` into a `remaster` folder beside
them. The Python tools (`tools/`, `re/`) need Python 3 with numpy, scipy and Pillow.

## Repository layout

| Path | Content |
|---|---|
| `HEAVEN7W.EXE`, `FILE_ID.DIZ`, `H7INFO.SWF` | the original release by Exceed, unchanged |
| `host/` | host DLL: stands in for DirectDraw, DirectSound and timing; GPU ray tracer |
| `player/` | launcher, playback, frame farm, video export |
| `tools/` | sound processing, letter shapes, reference ray tracer |
| `re/` | scripts and listings from analysing the original |
| `docs/` | notes on the engine |

## Rights and removal

The original intro and its soundtrack belong to Exceed and its members; they are included here
unchanged, for preservation and because the remaster needs the original program to run. The new
code is released into the public domain (see [LICENSE](LICENSE)).

**If you are one of the authors or hold rights in Heaven Seven and want this repository changed
or removed: please do not hesitate. Open an issue or contact me through GitHub and I will take it
offline immediately.**
