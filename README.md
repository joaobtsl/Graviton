# Graviton

A personal **2D gravitational simulation laboratory** written in **C++20**.

Graviton is being built to make gravity easier to understand by turning equations into a system that can be manipulated, measured and eventually visualized. The project begins with a small Newtonian simulation core and grows toward a configurable environment for comparing physical and numerical behavior.

> Development order: **correct → measurable → visual → flexible → fast**.

## Status

**Planning / initial implementation.**

The project specification is defined, but the first physical core is intentionally being built before the GUI and before broad architectural abstraction.

## Baseline

- C++20
- 2D
- Newtonian gravity
- N-body interaction
- SI units
- `double` precision
- Euler integration first
- bodies with mass and radius
- core independent of the GUI

## Intended capabilities

The project is expected to grow to support:

- orbital systems;
- collisions;
- perfectly inelastic body merging;
- center-of-mass calculations;
- trajectory history;
- configurable gravitational softening;
- fixed bodies;
- external gravitational effects;
- procedural scenario generation;
- selectable effects and parameters;
- multiple numerical integrators;
- graphical visualization;
- numerical/performance comparisons using `float`;
- SIMD and multithreading experiments after profiling.

## What Graviton is not

The initial project is not intended to simulate:

- 3D systems;
- relativity;
- fluids;
- deformable bodies;
- realistic fragmentation;
- atmospheres;
- electromagnetism.

The point is to understand and extend a consistent Newtonian 2D system before adding more physical complexity.

## Development philosophy

The first version stays deliberately concrete.

The project will not begin with a large inheritance tree, plugin system, generic force framework or speculative architecture. The initial implementation will solve the problem directly. When a second real implementation appears — for example, a second numerical integrator — the duplicated concept can then be extracted into an appropriate abstraction.

The graphical interface follows the same rule: the simulation core must work and be testable without it.

## Initial implementation

The first milestone is intentionally small:

1. implement `Vector2`;
2. implement `Body`;
3. create a two-body scenario;
4. calculate Newtonian gravity;
5. calculate acceleration;
6. advance the system with Euler integration;
7. verify the behavior.

Only after this works does the project expand to N-body behavior, collisions, trajectories, visualization and configurability.

## Documentation

The authoritative project definition is in [`SPEC.md`](./SPEC.md).

It records:

- the problem statement;
- project scope;
- functional and non-functional requirements;
- physical and numerical assumptions;
- architectural boundaries;
- implementation stages;
- verification criteria;
- decisions intentionally left open.

## Build

The build system has not yet been selected. Build instructions will be added once the initial source structure is established.

## GUI

The GUI framework has not yet been selected.

This is intentional: visualization comes after the simulation core and must remain a separate layer rather than becoming part of the physics implementation.

## Repository naming

The repository/project name is **`graviton.cpp`**; the software itself is referred to simply as **Graviton** throughout the documentation.

