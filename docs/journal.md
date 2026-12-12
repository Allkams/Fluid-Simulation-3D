## 2026-12-12 · P0.1 Build, run, and record a baseline
**Did:** Test run.
**Numbers:** 100-130 fps forced → stable. Debug build: 40 fps.
**Learned:** Nothing yet.
**Confused by:** .
**Explain it back:** ...
**Next step:** Start and resolve things.

### Baseline

| Build   | Sim path | Particles | FPS       | Frame time (ms) | Notes                 |
|---------|----------|-----------|-----------|-----------------|-----------------------|
| Release | CPU      | 10000     | 100–130   | ~7.7–10         |                       |
| Debug   | CPU      | 10000     | 40        | ~25             |                       |
| Release | GPU      | ?         | ?         | ?               | Not working           |

**Machine:** CPU Intel Core i5 @ 3.10GHz · GPU Unknown, computer have (Intel Iris Xe Graphics, NVIDIA GeForce RTX 3060 Laptop GPU) · driver ?

### Bugs

#### B1 · Over energised corners, worse with low fps
- **Seen:** In corners of the simulation box it looks like particles speed up and in the corners they fly up and lands on top. This becomes worse with lower fps.
- **Repro:** Current build with baseline tag on github. No special settings.
- **Expected:** Calm flow
- **Suspect:** fluidSimCPU.cc -> viscosity
- **Status:** open

#### B2 · Pressure going crazy on low fps
- **Seen:** When having less than 40 fps the fluid can not settle, it jumps and shoot around like crazy.
- **Repro:** Current build with basline tag on github. Require low fps.
- **Expected:** Calm flow on all fps, only rendering should lag behind but calculations should be stable.
- **Suspect:** time-space in program.
- **Status:** open

### /W4 warnings (not fixed yet)

/W4 turned on for `core`, `render`, `physics`, `misc`, `fluidsim`. Clean Debug rebuild. Nothing was reported for `core`, `misc` or `fluidsim` source files.

#### Ours: 50 warnings

| Code  | Count | What it means | Where |
|-------|-------|---------------|-------|
| C4100 | 19 | Unreferenced function parameter | physicsWorld.cc 112 `Centre`, 313 `pos` `vel`, 518 `centre` · RenderBasic.cc 85 `height` · shader.cc 120 & 134 `name` `value` · window.cc 34 `source` `id` `length` `userParam`, 368 `window`, 378 `window` `focus`, 399 `window` `files` `args` |
| C4244 | 11 | Conversion that may lose data | physicsWorld.cc 139 (float→int and int→float), 351, 395, 449, 490, 491 (T→uint32_t) · window.cc 258 (×2), 259, 260 (T→int32) |
| C4458 | 9 | Declaration hides a class member | shader.cc 26 `vsPath` `fsPath` · window.cc 178 `width` `height`, 250 `width` `height`, 264 `title`, 275 `width` `height` |
| C4189 | 3 | Local variable initialized but never used | physicsWorld.cc 523 `TotalOffsetFromCenterHeight`, 524 `TotalOffsetFromCenterDepth` · window.cc 172 `font` |
| C4018 | 3 | Signed/unsigned comparison | physicsWorld.cc 386, 440, 532 |
| C4101 | 3 | Unreferenced local variable | computeshader.cc 22 `e` · shader.cc 63 `success`, 64 `info` |
| C4067 | 1 | Unexpected tokens after preprocessor directive | physicsWorld.h 20 |

**Worth a closer look:**
- **physicsWorld.h:20** is a typo: `#include <vector>s`. Harmless now, but easy to fix.
- **physicsWorld.cc 351/395/449/490/491:** neighbour indices and cell keys are read from `spatialLookup` (float vector components) into `uint32_t`. Floats store integers exactly only up to 2^24 (about 16.7 M), and keys like `UINT32_MAX` can't be stored exactly at all. Fine at 10 000 particles, but a possible source of wrong neighbour lookups as numbers grow.
- **physicsWorld.cc 139:** `int RowSize = ceil(powf(...))`, a float result truncated to int. Probably intended, just make it explicit.
- **physicsWorld.cc 386/440/532:** signed/unsigned loop comparisons. Only a problem if a signed value can go negative.
- **physicsWorld.cc 523/524 and the unused `centre` parameters:** spawn/centering code that computes values but never uses them. Possibly unfinished logic.
- **shader.cc 63/64 (`success`, `info`):** looks like shader compile/link error checking that is declared but never done. Worth having when debugging the GPU path.

#### exts: 30 warnings (not ours, leave alone)

| Code  | Count | Where | Note |
|-------|-------|-------|------|
| C4996 | 26 | soloud (`sprintf`, `_controlfp`), nanovg fontstash.h (`fopen`, `strncpy`) | Level-3 "unsafe CRT function" warnings. They show up without /W4 too; /W4 isn't what caused them. |
| C4201 | 4 | glm detail/type_quat.hpp:45 (nameless struct/union) | Comes from glm headers included through `config.h` into our targets. Can be silenced with `/external:anglebrackets /external:W0`. |

