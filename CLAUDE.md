# astable

Six 555 timers into a television's deflection yoke, as an FFGL **source** for
Resolume Arena/Avenue. C++/GLSL, CMake MODULE → universal `.bundle` (macOS) +
Windows `.dll`. MIT.

Read `AGENTS.md` before changing the 555 model, the patch bay or the preset
coverage.

## Commands (CMake)
- Configure: `cmake -B build -DCMAKE_BUILD_TYPE=Release`
- Fast dev build: add `-DCMAKE_OSX_ARCHITECTURES=arm64`
- Build: `cmake --build build`
- Install into Arena: `cmake --install build`
- Render a frame offline: `./build/attest --out /tmp/f.png --size 1920x1080 --preset 4`
- Set anything by name: `--set "Ch1 Ra=0.4" --set "X Source=7"` (repeatable)
- List parameters, with the units the host is shown: `./build/attest --list`
- Inject audio the host would have sent: `--audio 0.8`
- Raw frames for the video pipeline: `./build/attest --pipe --width 1920 --height 1080 [--frames N] [--fps 60] [--script cues.txt] | ffmpeg -f rawvideo -pix_fmt rgba -s 1920x1080 -r 60 -i - out.mov`
  (a **source** reads nothing, so `--pipe` has no stdin side; with no `--frames`
  it writes until the reader hangs up. `--script` is `frame  Parameter Name  value`,
  the fleet's format, and refuses a name that is not a parameter.)

## Verify
- Everything: `tools/verify.sh` (fresh universal build + 34 checks with oxbow, 30
  without, ~14 s). From a worktree it finds oxbow only if the MAIN checkout's
  sibling `oxbow/build/oxbow` exists: otherwise `OXBOW=/path/to/oxbow tools/verify.sh`.
  The Arena preset XML half is skipped without the stoatworks-backend checkout.
- The demo's shaders are still the plugin's: `python3 demo/tools/check_shaders.py`
- The datasheet formula: `./build/attest --period`
- The capacitor's swing against pin 5: `./build/attest --swing`
- The mark/space pot moves duty, not period: `./build/attest --markspace`
- Two squares into X and Y are four dots: `./build/attest --dots`
- A coil's step response: `./build/attest --yoke`
- Brightness is independent of beam speed: `./build/attest --energy`
- Presets render, differ, and row 1 = the defaults: `./build/attest --presets --defaults`
- No name over 16 characters: `./build/attest --names`
- The constructor takes microseconds and touches no file: `./build/attest --ctor`
  (must be the first construction in the process; verify.sh runs it on its own)
- Every GL binding the renderer touches comes back as found: `./build/attest --glstate`
- The source's rim is straight colour: `./build/attest --straight`
- Face Aspect, Focus or a thumbnail repeat reallocate only at a rung: `./build/attest --realloc`
- Drawn as Resolume draws it: `--repeat N` on `--out`/`--pipe` draws every frame N
  times at one SetTime. verify.sh pipes 90 frames of four cases (the defaults,
  Lissajous Crawl on P39, Raster, audio into Ch1's pin 5) once and with
  `--repeat 3`, and requires the same bytes.
- No dead controls: `python3 tools/sweep.py` (`--size WxH`, `--jobs N`)
- Render cost: `./build/attest --bench`
- Registers in a real host: `~/Projects/resolume/oxbow/build/oxbow selftest build/Astable.bundle`
- Resolume's preset menu is current: `python3 tools/arena_presets_table.py --check`,
  then the kit's `build . --check` (verify.sh runs both)

## Presets in Resolume's own menu
From 0.1.2 the plugin writes eleven presets into
`Documents/Resolume Arena/Presets/Sources/SW Astable/` on first load in Arena or
Avenue: the seven rows of `source/Presets.h`, plus Crawl P39, Raster Amber, Four
Dots Long Green and Four Dots Audio from `presets/arena-extra.json`.
- Change a row in `Presets.h` or an extra, then:
  1. `python3 tools/arena_presets_table.py` regenerates `presets/arena.json`. It
     compiles a tiny C++ dumper of `source/Presets.h` (the rows are constexpr
     builders, not literals), so it needs a C++17 compiler (`$CXX` or `c++`).
  2. `python3 ~/Projects/infrastructure/stoatworks-backend/resolume-presets/arena_presets.py build .`
     writes `presets/arena/**.xml`, which CMake compiles in
     (`arena_presets_embed(astable_core … AT01)`).
  3. Rebuild, install, restart Arena, then `arena_presets.py check .`.
  4. `tools/verify.sh` checks both generated files are current.
- A factory row sets Preset and its 73 columns and `leave`s Phosphor and
  Persistence (the Preset control leaves them alone). The extras may set them:
  the first three name a row and a phosphor; Four Dots Audio is Custom (the
  defaults ARE Four Dots) with Ch1 CV Source = Audio at depth 1. `keep`: Vcc,
  Audio, Audio Gain, Focus, Face Aspect, Corner Radius, Overscan.
- Arena keeps a control by NAME, and FFGL cuts names at 16 characters: a rename
  resets saved compositions, presets and OSC/REST/Companion bindings.
- `source/ArenaPresets.{h,cpp}` and `cmake/ArenaPresets.cmake` are vendored from
  the kit: fix the master and re-run `resolume-presets/sync.sh`, never the copy.
  `installBundled` runs in the constructor, once per process, only in
  Arena/Avenue; it never deletes, never overwrites a file it didn't write, keeps
  its ledger in Application Support / %APPDATA%. `STOATWORKS_ARENA_PRESETS=off`
  stops it. Its log callback (`presetLog`) is the one path that opens the log
  from a constructor.
- In Arena 7.29 on macOS every one is listed and applies exactly what arena.json
  asks for (`arena_presets.py check`), and the contact sheet looked right. On
  Windows: in Arena 7.27.1 in a virtual machine with no graphics card, the CI build loads with all 87 controls as they should be, draws, and lists all eleven presets, each recalling exactly.

## Notes
- ☠️ **Resolume draws each instant several times** (preview, output, thumbnails)
  with the same SetTime, and the clock's 1/240 s floor made each extra call step
  the timers, the yoke's coupling and coils, the audio follower and the phosphor:
  at three draws a frame the circuit ran 1.5× and trails faded early.
  `Clock::Update` sets `Repeated()` for a host time that moved less than
  `kRepeatSeconds` (0.5 ms), at most `kMaxRepeats` (8) in a row; on a repeat
  nothing in the clock moves and `ProcessOpenGL` calls `beam.Present()` (no decay,
  no deposit, into any size of target) instead of stepping anything. Past 8 the
  clock has stopped and every call counts again. vectrix 0.1.14 has its own guard
  without the stopped-clock limit.
- ☠️ **A SOURCE's output is read as STRAIGHT alpha** (an effect's premultiplied).
  `rp.straightAlpha = true` makes the glass pass divide the face's light by its
  coverage (`StraightOut`); premultiplied, the antialiased rim was darkened twice.
  The demo's canvas is premultiplied and sets `StraightOut` 0. `--straight`.
- ☠️ **Hand the host's GL state back as found.** `SavedGLState` covers the VAO,
  array buffer, program, active unit, textures on units 0-2, both framebuffers
  and the clear colour as well as blend and viewport; the SDK's Scoped* helpers
  and `quad.Draw()` leave 0 behind, and `ScopeBuffer::ClearTo` sets the clear
  colour. `--glstate`.
- ☠️ **No shell and no file work in the constructor.** `diag::init()` moved to
  `InitGL` (6.4 ms → ~68 µs); Arena 7.29 builds an instance while another thread
  deinitialises the last, and Spasis crashed Arena with a slow constructor.
  Diag's folder is mkdir(2), never `std::system( "mkdir -p" )`. The only file
  work left in a constructor is `installBundled` (once per process, in Arena).
- **Face Aspect's buffer width snaps UP a ladder** {1, 1.25, 4/3, 1.5, 1.6, 16/9,
  2} (`kAspectLadder` in `Tube.cpp`), so a drag reallocates at a rung, not every
  frame (241 allocations → 7). The 4:3 default lands on a rung and is unchanged;
  a value between rungs is resampled from a wider buffer (worst 22/255, at
  Face Aspect 0.2). Outside 1:1-2:1 the width is exact, as before.
- **The audio follower may snap down only on its first frame.** `dt <= 0` used to
  snap it, which under repeat draws would never release; unreachable today (the
  guard and the 1/240 s floor), kept so it stays that way.
- **The picture is where the beam went.** Nothing is drawn as a shape. If you
  are tempted to draw one, either it already falls out of the circuit or the
  circuit is wrong somewhere and that is the bug.
- **`Timer555::Step` solves its comparator crossings, it does not sample them.**
  A sampled comparator is up to a sample late every cycle, always in the same
  direction, which is a 1% period error at 96 samples a period — exactly the
  tolerance the plugin claims. Do not "simplify" this to a threshold test.
- **The capacitor discharges toward ground, not toward a saturated transistor's
  0.1 V.** The datasheet's 0.693 assumes ground; a tenth of a volt puts the
  trigger crossing 1.2% early at 9 V.
- **`dt` lives in the sample**, not in a block-wide rate. That is what makes
  brightness independent of the engine rate as an identity.
- **Sample 0 of a block is the previous block's last state, un-stepped**, so
  the n-1 intervals cover exactly one frame. vectrix does this differently.
- **A parameter change must NOT reset the timers** — the opposite of the
  fleet's GPU habit. `Bench::SetParams` is called every frame.
- **The engine rate is chosen per frame from the fastest running channel**
  (96 samples a period, clamped to 24–384 kHz). Changing it costs nothing: the
  timers' state is a voltage, not a sample index.
- **The yoke amplifier is capacitor-coupled** (2 s), because a 555's output is
  not symmetric about Vcc/2 and a DC-coupled amplifier would put the figure off
  centre and move it when Vcc changed.
- **Presets are an OVERRIDE, not a write** — Resolume does not reliably consume
  value events (Arena 7.29 does, but only on a layer that is rendering).
  `Effective()` is the one place that reads them.
- `SetParamInfo` clamps a STANDARD default into 0..1 before `SetParamRange` can
  widen it, so every ranged control is 0..1 and the units live in `Controls.cpp`.
- **An option's range reads back as 0..1 whatever its element count**, so never
  drive a dropdown from `GetParamRange`. The sweep has its own table.
- Override `SetTextParameter` to return FF_SUCCESS for the About block, or no
  host can instantiate the plugin at all.
- `astable_core` is an OBJECT library, not STATIC — the plugin registers itself
  from a file-scope constructor nothing references by name.
- macOS build must be universal. Verify with `lipo`, never the build log.
- FFGL id is `AT01`; display name `SW Astable` (16 chars, not null-terminated).
- `sample`, `input`, `output`, `filter`, `common`, `active`, `half`, `patch`
  are GLSL reserved words. Shader errors surface only at runtime, in the log.
- `source/render/` is **vectrix's renderer, copied**, now synced with vectrix
  0.1.14's `Present()` and straight alpha (Glass's `StraightOut`, the effect-build
  Mix) plus astable's own changes, each marked "Changed here" at the top of the
  file: the wider `SavedGLState`, `faceWidthFor`'s aspect ladder,
  `FaceAllocations()`, and `Present()` into any size of target. `signal/Clock.*`
  carries astable's repeat guard. Fixes belong upstream too — see ATTRIBUTIONS.md.
- `demo/` is the browser demo at astable-demo.stoatworks-labs.com: the plugin's
  own nine GLSL fragments copied verbatim plus a JavaScript port of the whole
  engine. `demo/vendor/` is the shared kit — do not edit it; it is copied in by
  `stoatworks-backend/resolume-demo/sync.sh astable`. Deploy from the repo root
  with `cf-run npx wrangler deploy`, and verify by CONTENT: a wrong page still
  answers 200. 0.1.2 changed `plugin.js` (the glass shader's `StraightOut`, set 0
  for the premultiplied canvas, and the Face Aspect ladder), so the page changes
  when that reaches main (`deploy.yml`; check the live page by content after).
  The repeat guard is not ported: the page draws each instant once.

## Not done yet
- Registered, loaded and instantiated in Resolume Arena 7.27.1 on Windows
  (2026-09-21) on Mesa llvmpipe, with the four dwell dots visible in Arena's
  preview. v0.1.2 loaded in Arena 7.29 on macOS (2026-11-28) and its eleven
  presets checked there (`arena_presets.py check`, contact sheet by eye); the
  repeat, alpha and GL fixes are proved in attest, not in Arena. v0.1.2 on
  Windows: in Arena 7.27.1 in a virtual machine with no graphics card, the CI build loads with all 87 controls as they should be, draws, and lists all eleven presets, each recalling exactly. Nothing was timed in a host — the ms/frame figures
  are attest on macOS. No long session, no composition save/reload.
- Four Dots Audio has never had real audio: no host audio has reached the plugin.
- Never checked against a real 555.
- The Windows x64 DLL that ran in Arena was cross-compiled by hand in the
  Parallels guest (412,672 B, `plugMain` exported). CI builds x64 Windows itself
  now and has passed; that build has never been in front of Arena.
- Driving Arena on win-lab: an ssh session has no desktop, so launch Arena via
  the session-1 scheduled task `C:\arena-lab\s1.ps1`; Arena's REST API lists
  plugins by `idstring` (`AT01`) and its add-effect endpoint returns 200 without
  adding anything, so instantiate from Arena's own browser. See `AGENTS.md`.
- No user guide, no OpenFX port. (The video exists: README's *Watch it*.)
- The browser demo is live but has only been driven on macOS Chrome. It is a
  port and not a measurement: WebGL2 gives GLSL ES 3.00, not desktop GL 4.1
  core, and nothing on the page checks anything.
- `ATTRIBUTIONS.md` is still a provisional hand copy — `sync-attributions.py`
  does not know this repo. `StoatworksAbout.h` is generated by `sync-about.py`
  now, with `guide=""`; do not hand-edit it.

## Diagnostics

`source/Diag.{h,cpp}` — log file only, no crash handler (this runs inside
Resolume). Opened at `InitGL` since 0.1.2 (`ASTABLE_LOG_DIR` overrides the
folder; `--ctor` uses it), or once from the first constructor in Arena when the
preset installer has something to say.

    ~/Library/Logs/astable/astable.YYYY-MM-DD.log
