# Astable

> **AI-assisted project.** This codebase was created with [Claude](https://claude.com/claude-code)
> (Anthropic), directed and reviewed by a human author. **An earlier build was registered,
> loaded and instantiated in Resolume Arena 7.27.1 on Windows, on a software rasteriser. v0.1.2
> has been loaded in Arena 7.29 on macOS, where every preset in Resolume's own menu is listed
> and applies exactly the values it should; v0.1.2 on Windows: in Arena 7.27.1 in a virtual machine with no graphics card, the CI build loads with all 87 controls as they should be, draws, and lists all eleven presets, each recalling exactly** (see
> [Status](#status)). The circuit is measured
> rather than taken on trust: `attest --period` drives ten (Ra, Rb, C) triples through the
> simulated timers and fails if the period misses 0.693 (Ra + 2Rb) C or the duty misses
> (Ra + Rb) / (Ra + 2Rb) by more than 1%, `attest --swing` checks the capacitor runs between
> V5/2 and V5, and `attest --yoke` fits a coil's step response and fails if the time constant is
> more than 1% out. A control sweep fails if any parameter turns out to do nothing.

Six 555 timers on a breadboard, patched into the X, Y and brightness of a
television's deflection yoke, as an FFGL source plugin for
[Resolume](https://resolume.com) Arena and Avenue. You set resistors and
capacitors, and the picture is wherever the beam ends up: dots, lines, curves,
and Lissajous figures that crawl about because nothing is phase-locked.

The [project page](https://stoatworks-labs.com/software/astable/) has the downloads and the video.

![A 3:2 figure in white phosphor on a rounded 4:3 tube face, bright where the beam turns around](docs/hero.png)

<sub>Rendered by the plugin's own offline harness in a headless GL context, not
a Resolume screen capture: frames through the shipped plugin class itself. The
figure is brightest at its turnarounds because that's where the beam is
slowest, and the yellow trailing edge is P4's slow layer.</sub>

## Watch it

[![Astable — six 555 timers into a television's deflection yoke](docs/video-thumb.png)](https://www.youtube.com/watch?v=esjDxRNtgLs)

[**Astable — six 555 timers into a television's yoke**](https://www.youtube.com/watch?v=esjDxRNtgLs)
(55 seconds). Seven presets, seven beats, in the order they sit in the dropdown:
the four dwell dots two square waves make, an RC stretching them into lines, the
capacitors bending every edge into a curve, the figure precessing and breathing
because nothing is phase-locked, one timer's capacitor on another's pin 5
sweeping first the frequency and then the dwell, and the raster. It's all the
plugin's own output. An FFGL source doesn't have a window to film, so the footage
is rendered by this repo's `attest --pipe` harness, from the same class Resolume
loads, rather than screen recorded, and it reads no clip, because a source makes
its own picture.

**[Try it in your browser](https://astable-demo.stoatworks-labs.com)**: the
plugin's own shaders ported to WebGL2 over a JavaScript port of the 555 engine,
with every control and every preset. It's a port rather than the plugin, so have
a read of [what the page says it doesn't reproduce](https://astable-demo.stoatworks-labs.com).

<!-- downloads:start -->

## Download

**[v0.1.1](https://github.com/stoatworks-labs/astable/releases/tag/v0.1.1)** — prebuilt for macOS and Windows. Pick your platform:

<details>
<summary><b>macOS</b> — Universal (Apple Silicon + Intel)</summary>

| Build | Download | Size |
| --- | --- | --- |
| Universal (Apple Silicon + Intel) · .dmg disk image | [`astable-0.1.1-macos-universal.dmg`](https://github.com/stoatworks-labs/astable/releases/download/v0.1.1/astable-0.1.1-macos-universal.dmg) | 249 KB |
| Universal (Apple Silicon + Intel) · .zip archive | [`astable-macos-universal.zip`](https://github.com/stoatworks-labs/astable/releases/latest/download/astable-macos-universal.zip) | 206 KB |

</details>

<details>
<summary><b>Windows</b> — x64</summary>

| Build | Download | Size |
| --- | --- | --- |
| x64 · .exe installer | [`astable-0.1.1-windows-x86_64-setup.exe`](https://github.com/stoatworks-labs/astable/releases/download/v0.1.1/astable-0.1.1-windows-x86_64-setup.exe) | 235 KB |
| x64 · .zip archive | [`astable-windows-x86_64.zip`](https://github.com/stoatworks-labs/astable/releases/latest/download/astable-windows-x86_64.zip) | 128 KB |

</details>

All builds, checksums and release notes: [github.com/stoatworks-labs/astable/releases](https://github.com/stoatworks-labs/astable/releases).

macOS builds are signed and notarised and open normally. The Windows builds are unsigned, so SmartScreen warns once.

<!-- downloads:end -->

## The one idea

**Nothing here is drawn as a shape. The picture is where the beam went.**

Each timer is simulated at the component level (a capacitor, two comparators,
a flip-flop), and whatever its output and its capacitor are doing is what the
yoke is fed. The renderer deposits a fixed quantum of energy per sample
interval and spreads it over the distance the beam covered, so brightness
proportional to dwell time is what "equal energy per unit time" *means* rather
than a term applied on top.

Everything below falls out of that. None of it was bolted on as a feature.

- **Two square waves into X and Y give four dots.** The beam sits at a rail,
  crosses to the next in a single interval, and sits again, so the corners get
  nearly all the light and the crossings are faint lines. `attest --dots`
  measures it: **100% of the frame's light** lands in the four spots.
- **An RC on an output turns the dots into lines**, brightest at the end the
  beam is slowest at, because now X takes time to get across.
- **The capacitors instead of the outputs give curves.** The capacitor
  waveform is an exponential between Vcc/3 and 2Vcc/3, so every edge of the
  figure bends.
- **The figure precesses and breathes.** The oscillators are free-running and
  nothing is phase-locked, so two channels a capacitor's tolerance apart beat
  at a few hertz and walk through every phase relationship. That crawl is the
  charm, and it's also why the four dots take a full beat period to all appear.
- **One timer's capacitor into another's pin 5 is FM.** The control-voltage pin
  is the threshold, so driving it sweeps both the frequency and the duty.
- **A yoke is magnetic.** Coil current lags voltage through L/R, so fast edges
  round off and the figure is squarer at low frequency than at high.
- **The Maddi mark/space trick** (a pot across the timing path so the charge
  and discharge share one total resistance) moves the duty and leaves the
  period where it was. `attest --markspace` holds the period to 0.5% while the
  duty goes from 26% to 89%.

## Controls

Eighty-seven of them, in eleven groups. That's a lot, and the straight answer to
"how do I use this?" is **start from a Preset**, at the bottom.

**Channel 1–6** — `Ra`, `Rb`, `C Decade`, `C Fine`, `CV Source`, `CV Depth`,
`Mark-Space`, `Reset`, `Filter`, `Level`.

Resistors are 1 kΩ–1 MΩ and capacitors 1 nF–100 µF, as a decade plus a fine
multiplier so a value reads off like a real part: "100 nF × 1.01" is a 100 nF
capacitor that's 1% high, which is what two parts out of the same bag are. The
panel shows the real units: `10.0 kR`, `101.0 nF`, `76% high`, `1.34 ms`.

`Reset` is pin 4: off holds the output low and discharges the capacitor.
`Filter` is an RC on pin 3 measured **in that channel's own periods**, so it
means the same thing on a 2 Hz timer as on a 2 kHz one. `CV Source` is pin 5:
any channel's output or capacitor, or the audio.

**Patch** — `X Source`, `Y Source`, `Z Source`, `X Gain`, `Y Gain`, `X Offset`,
`Y Offset`, `Z Mode`. Each source picks any channel's output, capacitor or
filtered output. `Z Mode` is Off, Blank When Low, or Brightness Follows.

**Yoke** — `Coil X`, `Coil Y` (the L/R lag per axis; 0 is an electrostatic
scope), `Deflection Gain`, `Amp Rail` (where the deflection amplifier runs out
of headroom and clips).

**Supply** — `Vcc` (5–15 V, shared), `Audio`, `Audio Gain`.

**Tube** — `Phosphor`, `Persistence`, `Focus`, `Face Aspect`, `Corner Radius`,
`Overscan`, `Brightness`. Eight phosphors, from a measured table: **P4** is the
monochrome television white and the default, **P22** is a colour set's three
phosphors driven as one white with the red's millisecond lag intact, and the
other six are vectrix's scope phosphors. Changing phosphor changes the
brightness, because the efficiencies are real.

**Presets** — Four Dots, Lines, Curves, Lissajous Crawl, FM, Duty Sweep,
Raster. Each is the next thing the video does, and each is a whole breadboard
rather than a set of slider positions. A preset covers the six channels, the
patch bay, the yoke and Brightness; the supply and the rest of the tube are left
alone, because which television this is on is a different question from which
breadboard you're watching.

`Face Aspect` is continuous, but from v0.1.2 the face's buffer only changes
width at the common face shapes (1:1, 5:4, 4:3, 3:2, 16:10, 16:9 and 2:1), so
dragging it no longer wipes the trail on every frame. A face between two of
those is drawn from the next wider buffer, which resamples it slightly.

## Presets in Resolume's own menu

From v0.1.2 Astable also puts eleven presets in **Resolume's own preset menu**
(the dropdown at the top of the source's panel): the seven above, which also set
the Preset control so the two agree, and four that are Arena-only:

- **Crawl P39**: Lissajous Crawl on the P39 very-long phosphor.
- **Raster Amber**: Raster on P7, the blue/amber phosphor.
- **Four Dots Long Green**: Four Dots on P2, the long green, so each dot drags a
  comet tail.
- **Four Dots Audio**: Four Dots with Arena's audio into channel 1's pin 5 at
  full depth. It responds once audio is routed to the clip.

There's nothing to install. The first time Arena or Avenue loads Astable, it
writes them into `Documents/Resolume Arena/Presets/Sources/SW Astable/`
(Avenue's own folder in Avenue) before Resolume reads that folder. Loaded
anywhere else, it writes nothing. The seven from the Preset control leave the
phosphor and its persistence where you set them, as the Preset control does; the
first three extras pair a figure with a phosphor, so they set both. None of them
touches Vcc, Audio, Audio Gain, Focus, Face Aspect, Corner Radius or Overscan.
Astable only replaces a preset it wrote and you haven't changed: edit one and
yours stays, delete one and it stays gone. Delete the folder to get them all
back, or set the environment variable `STOATWORKS_ARENA_PRESETS=off` to stop it
writing anything.

## Fixed in v0.1.2

- **The circuit ran about half as fast again in Resolume, and trails faded
  early.** Resolume draws each instant two or three times (its preview, its
  output, its thumbnails) at the same host time, and each of those draws stepped
  the timers, the yoke and the phosphor by another 1/240 s. A repeated draw now
  shows the frame already drawn and steps nothing; more than eight in a row is a
  stopped clock, and the circuit runs on as it always did.
- **The tube face's soft rim came out too dark.** Resolume reads a source's
  output as straight alpha, and Astable wrote premultiplied, so the antialiased
  edge was darkened by its own coverage a second time. It now writes straight
  alpha.
- **Dragging Face Aspect stuttered and wiped the trail on every frame**, because
  every new value reallocated all four face buffers: 241 allocations over a
  240-frame drag across its whole travel at 1080p, now 7 (see *Controls*).
- **The host's OpenGL state is handed back as it was found**: the vertex array,
  the array buffer, the program, the active texture unit, the textures on units
  0 to 2, both framebuffers and the clear colour, not only the blend and the
  viewport.
- **The constructor no longer touches the disk.** It used to open the log, and
  the first one in a process spawned a shell to make the log folder: about
  6.4 ms, where it now takes about 68 µs. The log opens at `InitGL`, and its
  folder is made with `mkdir(2)`.

## Where it comes from

Inspired by [Ms Mad Lemon](https://www.youtube.com/@MsMadLemon)'s
*What A 555 Timer Looks Like On A CRT TV* and its follow-ups, which do exactly
this with real 555s and a real television. The mark/space trick modelled here
comes from the comments on that series. [vectrix](https://github.com/stoatworks-labs/vectrix)
credits the same videos, and this plugin uses vectrix's beam renderer (see
[ATTRIBUTIONS.md](ATTRIBUTIONS.md)).

Astable is the other half of that pair: vectrix is an oscillator and a
pedalboard into a **lab scope**, and drives it with function generators and
guitar effects. Astable is six **555s on a breadboard** into a **television**,
and its controls are resistors and capacitors.

## Build

```bash
git clone --recursive https://github.com/stoatworks-labs/astable
cd astable
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cmake --install build      # into ~/Documents/Resolume Arena/Extra Effects
```

macOS builds are universal (Apple Silicon + Intel) by default; Windows needs
GLEW via vcpkg. C++17 + GLSL 4.10, FFGL 2.1 with the SDK as a submodule.

## Building and testing

```bash
tools/verify.sh              # everything: 34 checks with oxbow, about 14 seconds
./build/attest --period      # the datasheet formula, measured
./build/attest --dots        # two squares into X and Y really are four dots
./build/attest --yoke        # a coil's step response is the right exponential
python3 tools/sweep.py       # no dead controls
./build/attest --pipe --width 320 --height 180 --frames 90 --repeat 3 > /tmp/x.rgba   # drawn as Resolume draws it
```

`verify.sh` looks for a built oxbow beside the repo's checkout (from a git
worktree, beside the main checkout). Without one there, point `OXBOW` at a
built `oxbow` binary, or its four checks are skipped and 30 run. The second half of the Arena presets step needs the stoatworks-backend
checkout, and skips, saying so, without it.

`attest` drives the real plugin class in a headless GL context and its time
comes from a frame counter, so two runs of the same command produce identical
PNGs. `./build/attest --out /tmp/f.png --preset 4` renders a frame;
`--list` prints every parameter with the units the host is shown.

`--pipe` writes raw RGBA frames to stdout for the video pipeline. Astable is a
source, so unlike the effects' harnesses it reads nothing; there's no stdin
side:

```bash
./build/attest --pipe --width 1920 --height 1080 --frames 600 --preset 7 \
  | ffmpeg -f rawvideo -pix_fmt rgba -s 1920x1080 -r 60 -i - astable.mov
```

`--script cues.txt` automates parameters over the take, one
`frame  Parameter Name  value` per line, interpolated between keys, which is the
same format the rest of the fleet's harnesses take. Without `--frames` it writes
until the reader stops.

## Status

**v0.1.2, and still early days.** The table below dates from 2026-09-22; the
v0.1.2 rows and counts are from 2026-11-28.

**Verified on my Mac** (M4 Max, macOS 26.4), all 34 checks in
`tools/verify.sh` (30 without oxbow):

| check | what it establishes |
|---|---|
| `--period` | ten (Ra, Rb, C) triples from 120 Hz to 34 kHz: period and duty both within **0.01%** of the datasheet formula, measured from the edges the yoke sees. The part extremes (2.08 µs and 208 s periods) are exact against the flip-flop's own clock, including one driven at 0.80 samples per period |
| `--swing` | the capacitor runs between V5/2 and V5 within **0.04%**, at rest and with pin 5 driven up and down |
| `--recover` | a channel whose pin 5 has been driven for three seconds — sine and square, either side of its own rate, to full depth — is back at the datasheet period within **0.000%** once the CV is removed or pin 4 is pulsed, measured from edges counted afterwards |
| `--markspace` | the duty goes 26% → 89% while the period holds to **0.000%** |
| `--dots` | **100%** of a frame's light in four spots, accumulated over one 7.4 Hz beat |
| `--yoke` | a 2 ms coil's fitted time constant is **0.44%** out, and the trace is at **63.40%** one τ after the step |
| `--energy` | total light varies **0.0103%** across a 100:1 range of sweep speed |
| `--presets` | seven presets all render, all differ, and row 1 is byte-identical to the defaults |
| `--names` | no name or display string over FFGL's 16 characters |
| `--ctor` | the constructor takes microseconds (about 68 µs; it was 6.4 ms) and touches no file, the first in a fresh process included |
| `--glstate` | every GL binding the renderer touches comes back as the host had it |
| `--straight` | the source's rim is straight colour, as Resolume reads it |
| `--realloc` | dragging Face Aspect or Focus across its whole travel, or a thumbnail-sized repeat draw, reallocates the face only at a rung |
| `--repeat 3` | four runs (the defaults, Lissajous Crawl on P39 at long persistence, Raster, and audio into Ch1's pin 5) drawn three times a frame are the same 90 frames, byte for byte, as drawn once |
| `tools/sweep.py` | all **82** swept parameters measurably change the picture; 5 skipped with reasons |
| oxbow | the bundle registers, instantiates and lights pixels in a real FFGL host — reported as `SW Astable` / `AT01` / source |
| `demo/tools/check_shaders.py` | the browser demo's nine shader copies are byte-identical to `source/render/shaders/` |
| Arena presets | Resolume's preset menu matches the Preset control (`tools/arena_presets_table.py --check`), and the compiled-in XML matches that (the preset kit's `build . --check`) |

Render cost, from `attest --bench` on 2026-11-28: **0.384 ms/frame at 720p,
0.376 at 1080p, 0.838 at 4K**, about 2.3% of a 60 fps frame at 1080p. That's
macOS only; nothing has been timed on Windows.

### In Resolume Arena, on macOS — 2026-11-28

v0.1.2, a local build, loaded in **Arena 7.29** and driven through Arena's REST
API: all eleven presets in Resolume's own menu are listed and apply exactly the
values `presets/arena.json` asks for (`arena_presets.py check`, from
stoatworks-backend/resolume-presets), and a contact sheet of them looked right.
That check sets values and reads them back. The repeat-draw, alpha, Face Aspect
and GL-state fixes are proved in `attest`, not by measuring Arena. v0.1.2 on
Windows: in Arena 7.27.1 in a virtual machine with no graphics card, the CI build loads with all 87 controls as they should be, draws, and lists all eleven presets, each recalling exactly.

### In Resolume Arena, on Windows — 2026-09-21

The DLL taken to Arena was cross-compiled in the Parallels guest on this Mac
(ARM64 Windows 11, MSVC 2022 Build Tools, `cmake -A x64`, vcpkg triplet
`x64-windows-static-md`), because there's no x64 Windows machine in the local
build loop. It's **412,672 bytes** (the largest of the six plugins built that
day), and `dumpbin /EXPORTS` shows `plugMain`. The released DLL is a different
build, made on a GitHub runner, and hasn't been in front of Arena.

It then ran on **win-lab**, an x64 Windows 11 Pro VM with no GPU, so OpenGL came
from **Mesa llvmpipe** dropped in beside Arena: the plugin reported
`renderer=llvmpipe (LLVM 22.1.8, 256 bits)`, `4.5 (Core Profile) Mesa 26.2.0`.

| check | what it establishes |
|---|---|
| Arena registers it | Arena's own REST API lists `SW Astable` among 24 video sources, under `idstring` `AT01`, with the description the plugin declares |
| Arena loads the DLL | the plugin wrote `plugin loaded build=<stamp>` to its diag log under `%LOCALAPPDATA%\astable\`, carrying the stamp of the DLL built minutes earlier |
| Arena instantiates it, and the shaders compile | instantiated from Arena's **Sources** tab, where it created a clip, with the component values reading off in Arena's own inspector |
| the default preset is right inside the host | Arena's preview monitor showed **the four dwell dots** two square waves put on a yoke. That is a screenshot of the expected picture, not a measurement |
| the host clock unit detection is exercised by a real host | the same build logged `host clock scale 1.0 (seconds)` under oxbow and `host clock scale 0.001 (milliseconds)` under Arena — both right, and the first time that code has met a real host |
| `oxbow selftest`, x64 Windows | 120 frames, gl error 0x0, **PASS**, 35,482 of 921,600 pixels lit (3.9%) |
| no warnings | the diag log is clean of WARN, ERROR and FAIL |

**What isn't established yet:**

- **Nobody has watched it run on a GPU in Resolume.** The Windows run was
  entirely on llvmpipe, a software rasteriser, and says nothing about
  performance in a host. On macOS v0.1.2 has been loaded in Arena 7.29 and its
  presets checked, by values and a contact sheet, but no session was played
  through and nothing was timed there.
- **Nothing longer than a look was exercised in the host.** No long session and
  no composition save and reload. Presets from Resolume's own menu recall
  exactly in Arena 7.29 on macOS; whether the preset override makes sense to an
  operator over a session is still open, as is whether eighty-seven controls in
  eleven groups is usable rather than just present.
- **Nothing has been checked against a real 555.** The model follows the
  datasheet and the measurements agree with the datasheet, which is a claim
  about internal consistency, not about a part on a breadboard.
- **The Windows DLL that ran in Arena was not the one CI builds.** CI builds x64
  Windows on every push and the release workflow builds it again on a GitHub
  runner (both have run and passed), but the DLL put in front of Arena was
  cross-compiled by hand in the Parallels guest.
- **No audio has reached it from a host.** It was loaded in Arena, but no real
  audio arrived there either; the audio path has still only ever seen the
  harness's injected flat spectrum, so the bin count and the `sqrt` on the
  magnitudes are taken from the fleet's other plugins rather than measured here.
  Resolume's 64-bin FFT mapping remains an assumption.
- **Four Dots Audio has only been recalled, never heard.** Arena lists it and it
  sets channel 1's pin 5 to the audio at full depth, but no real audio has reached
  the plugin there (see the next point).
- No user guide and no OpenFX port, as neither was in scope for 0.1.1 or 0.1.2.
  The browser demo was on this list too and has since shipped; it's linked at
  the top.
- `ATTRIBUTIONS.md` is still a provisional hand copy in the shape the fleet's
  sync scripts generate. `source/StoatworksAbout.h` isn't: it's generated from
  the project's registration, and hand-editing it will be overwritten.

## Diagnostics

`source/Diag.{h,cpp}` writes a log file and nothing else: no crash handler,
since this runs inside someone else's host. It exists for the one failure that
actually happens: a shader that won't compile, which otherwise looks like "the
source does nothing" with no message anywhere. It's in `~/Library/Logs/astable/`
on macOS and `%LOCALAPPDATA%\astable\` on Windows, and that log is what proved
Arena had loaded the DLL and compiled the shaders. From v0.1.2 it opens at
`InitGL` rather than in the constructor, so the `plugin loaded build=` line comes
when the first clip is set up; in Arena or Avenue the first constructor may
open it early, once, to say which presets it wrote into Resolume's menu.

<!-- attributions:start -->
This project is built on other people's work — see [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
<!-- attributions:end -->

## Licence

MIT. See [LICENSE](LICENSE) and [ATTRIBUTIONS.md](ATTRIBUTIONS.md).
