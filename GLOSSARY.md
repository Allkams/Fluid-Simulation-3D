# Fluid Simulation

A particle-based (SPH) liquid simulation in the style of Müller 2003 and Clavet 2005, with a CPU and a GPU backend that must agree.

## Language

### Fluid model

**Double-density model**:
The fluid model in which every particle carries two densities (density and near density), each turned into its own pressure.
_Avoid_: double-density relaxation (until settled), DDR

**Density**:
How much particle mass surrounds a particle within the interaction radius, weighted by the density kernel.
_Avoid_: regular density, far density

**Near density**:
A second, short-range density, weighted by the near density kernel, whose pressure keeps particles from clumping together.
_Avoid_: near-field density, repulsion density

**Pressure**:
The quantity derived from how far a particle's density is from the target density; it pushes particles from crowded regions toward sparse ones.

**Near pressure**:
The pressure derived from near density; it only pushes particles apart.

**Target density**:
The density the fluid tries to settle at (ρ₀; called "rest density" in Müller and Clavet).
_Avoid_: rest density, density target

**Interaction radius**:
The distance beyond which particles have no influence on each other.
_Avoid_: smoothing radius, smoothing length, kernel radius, support radius, h (in prose)

**Neighbour**:
Another particle within the interaction radius of a given particle.
_Avoid_: neighbor (in docs)

### Kernels

**Density kernel**:
The weighting function used to compute density (a Spiky² shape).
_Avoid_: SmoothingPow2, Spiky2 (as the name)

**Near density kernel**:
The weighting function used to compute near density (a Spiky³ shape).
_Avoid_: SmoothingPow3, Spiky3 (as the name)

**Pressure kernel**:
The gradient of the density kernel, used to turn pressure into a push between neighbours.
_Avoid_: SmoothingDerivativePow2, spiky gradient

**Near pressure kernel**:
The gradient of the near density kernel, used to turn near pressure into a push between neighbours.
_Avoid_: SmoothingDerivativePow3

**Viscosity kernel**:
The weighting function used to blend neighbour velocities (a Poly6 shape).
_Avoid_: SmoothingViscoPoly6, poly6 (as the name)

### Tuning parameters

**Pressure multiplier**:
How strongly a density error turns into pressure (Clavet's k).
_Avoid_: stiffness, k

**Near pressure multiplier**:
How strongly near density turns into near pressure (Clavet's k_near).
_Avoid_: pressure near multiplier, near stiffness

**Viscosity strength**:
How strongly a particle's velocity is pulled toward its neighbours' velocities.

**Gravity scale**:
The magnitude of the downward acceleration applied to every particle.

### Space

**Bounds**:
The axis-aligned box the particles are kept inside.
_Avoid_: simulation box, container, bound scale

**Cell**:
One cube of the uniform grid used to find neighbours; its side equals the interaction radius.

**Cell coordinate**:
The integer grid position of the cell a point lies in.

**Cell hash**:
A number computed from a cell coordinate.
_Avoid_: hash (bare)

**Cell key**:
A cell hash reduced to the size of the spatial lookup.
_Avoid_: key (bare)

**Spatial lookup**:
The list of (particle, cell key) pairs, sorted by cell key, used to find all particles in a cell.

**Start index**:
The position of the first spatial lookup entry for a given cell key.
_Avoid_: spatial offset

**Neighbour cell offset**:
One of the 27 steps from a cell to itself or to an adjacent cell.

### Time

**Frame time**:
The wall-clock time between two rendered frames.
_Avoid_: delta time, dt (when meaning wall-clock)

**Time step**:
How much simulated time one simulation update advances.
_Avoid_: dt (in prose), tick

**Simulation time**:
The total simulated time elapsed since the simulation started.
_Avoid_: sim time (as a speed multiplier)

### Backends

**Backend**:
One complete implementation of the simulation step: the CPU backend or the GPU backend.
_Avoid_: sim path, simulation type

**Reference backend**:
The CPU backend, whose results define correct behaviour.

**Parity harness**:
The check that the GPU backend produces the same results as the reference backend.
