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
