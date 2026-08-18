# Graviton — Software Project Specification

**Repository:** `graviton.cpp`  
**Document:** Software Project Specification (SPS)  
**Version:** 0.1.0  
**Status:** Draft / Baseline for initial implementation  
**Date:** 2026-08-17  
**Language:** C++20  

---

## 1. Purpose

This document defines the problem, scope, requirements, technical constraints, physical model, architectural direction, development sequence, and acceptance criteria for **Graviton**.

Graviton is a personal two-dimensional gravitational simulation laboratory. Its primary purpose is to make gravitational behavior observable and manipulable while also serving as a progressively more sophisticated software-engineering project.

This specification is the authoritative description of **what the project is intended to become**. Implementation details may evolve, but changes that alter the intended behavior or scope should be reflected here.

---

## 2. Problem Statement

Gravity is simple to express mathematically for two point masses but becomes substantially harder to reason about intuitively when multiple moving bodies interact over time.

The project shall provide a simulation environment in which a user can define bodies and initial conditions, evolve the system under Newtonian gravity, observe phenomena such as orbits and collisions, and later vary physical and numerical models to compare their effects.

The project is intended to answer questions experimentally: change an initial condition, enable or disable an effect, alter a parameter or numerical method, run the system, and inspect the result.

---

## 3. Project Vision

Graviton shall evolve according to the following order of priorities:

> **Correct → measurable → visual → flexible → fast**

The first implementation shall favor a small, concrete, understandable core. Abstractions shall be introduced only when a second real implementation or use case makes the abstraction useful.

The simulator shall ultimately behave as a **customizable gravitational laboratory**, not merely as a fixed animation.

---

## 4. Scope

### 4.1 In scope

The intended project scope includes:

- two-dimensional simulation;
- Newtonian gravity;
- N-body interaction;
- orbital motion as an emergent result of initial conditions;
- bodies with mass and radius;
- collisions;
- perfectly inelastic merging of colliding bodies;
- system center-of-mass calculation;
- trajectory/history visualization;
- configurable gravitational softening;
- fixed bodies;
- optional external gravity;
- procedural body/scenario generation at a later stage;
- configurable physical effects and parameters;
- support for more than one numerical integration method after the initial implementation;
- graphical visualization after the core is functional;
- later numerical/performance experiments using `float`, SIMD, and multithreading.

### 4.2 Explicitly outside the initial scope

The following are not goals of the initial project:

- three-dimensional simulation;
- general or special relativity;
- fluid simulation;
- deformable bodies;
- realistic fragmentation;
- atmospheres;
- electromagnetic interaction;
- high-fidelity astrophysical production simulation.

These exclusions prevent the project from expanding before the Newtonian 2D core is understood and verified.

---

## 5. Definitions

| Term | Meaning in this project |
|---|---|
| Body | Simulated object with at least mass, radius, position and velocity. |
| N-body | System in which multiple bodies mutually interact gravitationally. |
| Fixed body | Body that exerts gravity but whose state is not changed by simulated forces. |
| Integrator | Numerical method used to advance position and velocity through time. |
| Softening | Modification of short-distance gravitational behavior used to avoid singular or excessively large forces at very small separations. |
| Merge | Perfectly inelastic collision in which two colliding bodies become one body. |
| External gravity | Gravitational influence not produced by the ordinary simulated body-to-body interactions. |
| Core | Physics and simulation code that must not depend on the graphical interface. |

---

## 6. Functional Requirements

Requirements are identified so that implementation and tests can refer to them unambiguously.

### FR-001 — Two-dimensional state

The simulator shall represent the position, velocity and acceleration of a body in two spatial dimensions.

### FR-002 — Body properties

A simulated body shall support, at minimum:

- mass;
- radius;
- position;
- velocity;
- simulation state required to update its motion;
- fixed/non-fixed behavior.

### FR-003 — N-body simulation

The simulator shall support a system containing an arbitrary number of active bodies within the limits of available memory and processing capacity.

### FR-004 — Newtonian mutual gravity

Each non-fixed body shall be able to receive gravitational acceleration resulting from the other gravity-producing bodies in the system.

### FR-005 — Time evolution

The simulator shall advance the physical state in discrete time steps using a numerical integration method.

### FR-006 — Euler integration

The first complete implementation shall include the Euler method as the initial integrator.

Euler is intentionally the starting point rather than the permanent numerical-method requirement.

### FR-007 — Fixed bodies

A fixed body shall be able to exert gravitational influence while remaining stationary under the simulated forces.

### FR-008 — Collision detection

The simulator shall detect collision between bodies using their physical radius representation.

### FR-009 — Perfectly inelastic merging

The simulator shall support collision handling in which colliding bodies merge into a single body.

The merge shall preserve total mass and linear momentum of the merged bodies, subject to floating-point error.

### FR-010 — Center of mass

The simulator shall be able to calculate the center of mass of the simulated system.

### FR-011 — Trajectory history

The simulator shall be able to retain sufficient historical position data to display body trajectories once visualization is implemented.

### FR-012 — Gravitational softening

The simulator shall support a configurable gravitational-softening mechanism.

Softening shall be possible to disable so that softened and unsoftened behavior can be compared.

### FR-013 — External gravity

The simulator shall later support an optional external gravitational influence in addition to ordinary N-body gravity.

### FR-014 — Procedural generation

A later version shall support procedural generation of bodies or initial scenarios.

### FR-015 — Configurable effects

The mature simulator shall allow supported physical effects to be enabled or disabled when meaningful for experimentation.

### FR-016 — Configurable parameters

The mature simulator shall allow relevant simulation and physical parameters to be changed without modification of the physics core source code.

### FR-017 — Replaceable numerical models

After more than one real implementation exists, the design shall allow numerical integration methods and other appropriate physical models to be exchanged for comparison.

---

## 7. Non-Functional Requirements

### NFR-001 — Language standard

The project shall be implemented in **C++20**.

### NFR-002 — Unit system

Physical quantities shall use the **International System of Units (SI)** internally unless a future presentation layer explicitly converts them for display.

Examples include meters, kilograms and seconds.

### NFR-003 — Primary numeric precision

The primary floating-point representation shall be `double`.

### NFR-004 — Numerical experiment with `float`

A later implementation or benchmark may provide a `float` variant for explicit comparison of numerical error, execution time and memory use. It shall not replace `double` as the baseline merely for optimization.

### NFR-005 — Core/UI independence

The simulation core shall not depend on the graphical user interface.

The physics simulation must be usable and testable before a GUI exists.

### NFR-006 — Correctness before optimization

Initial development shall prioritize understandable and verifiable behavior over performance optimizations.

### NFR-007 — Controlled abstraction

The project shall not introduce an abstraction solely in anticipation of hypothetical future implementations. Generalization should follow concrete duplication or the existence of a second model that requires a common interface.

### NFR-008 — Performance evolution

SIMD and multithreading are later optimization targets and shall not complicate the first correct implementation.

---

## 8. Physical Model

### 8.1 Baseline model

The baseline physical model is classical Newtonian gravitation.

For two bodies with masses \(m_1\) and \(m_2\) separated by distance \(r\), the magnitude of the gravitational force is:

\[
F = G\frac{m_1m_2}{r^2}
\]

The implementation shall apply the force in the direction connecting the bodies and use the resulting acceleration to update their states through the selected integrator.

### 8.2 N-body behavior

For an N-body system, the gravitational contribution from applicable bodies shall be accumulated for each body before or during the integration step according to the chosen implementation.

### 8.3 Orbits

Orbits are not a separately scripted effect. They shall emerge from Newtonian gravity, appropriate initial positions and velocities, and the behavior of the numerical integrator.

### 8.4 Collisions and merging

The initial merge model is perfectly inelastic:

- masses are combined;
- total linear momentum is preserved;
- the resulting velocity is derived from conservation of momentum.

The exact rule used to derive the merged body's radius remains an explicit implementation decision and shall be documented before collision merging is considered complete.

### 8.5 Softening

Gravitational softening shall be optional and configurable. The exact softening equation and default parameter are intentionally not fixed in this baseline specification; they shall be chosen and documented when the feature is implemented.

---

## 9. Numerical Model

### 9.1 Time

The simulation advances through discrete time steps of duration \(\Delta t\).

The time step is a simulation parameter and directly influences numerical error and stability.

### 9.2 Initial integrator

Euler integration is the required first implementation because it exposes the mechanics of numerical integration clearly.

The project is expected to gain at least one additional integrator later so its numerical behavior can be compared directly with Euler.

### 9.3 Precision policy

`double` is the reference representation. A future `float` implementation is an experiment, allowing the project to quantify the tradeoff between:

- error;
- runtime;
- memory consumption.

---

## 10. Architectural Direction

The following items describe **logical responsibilities**, not a mandatory class hierarchy. The first version should stay concrete.

### 10.1 `Vector2`

Represents two-dimensional mathematical quantities such as position, velocity, acceleration and direction.

Expected responsibilities include basic vector arithmetic and magnitude-related operations required by the simulation.

### 10.2 `Body`

Represents the physical state of one simulated body.

The body stores state; the project should avoid making `Body` responsible for the entire simulation algorithm.

### 10.3 Simulation / World

Owns or coordinates the collection of bodies and the progression of simulation time.

### 10.4 Gravity calculation

Contains or coordinates the calculation of Newtonian gravitational interaction.

The first implementation may be a direct concrete implementation rather than an abstract force-model hierarchy.

### 10.5 Integrator

Advances physical state in time.

The first implementation is Euler. A common abstraction becomes justified when a second integrator is actually introduced.

### 10.6 Collision handling

Detects physical overlap and applies the selected collision response, initially perfectly inelastic merging.

### 10.7 Diagnostics

Contains derived information that helps inspect the simulation, such as system center of mass and later measurements used to compare models.

### 10.8 Trajectory recording

Stores historical positions required by later visualization.

### 10.9 Presentation / GUI

Visualization is a separate layer built after the core simulation is functional. It may read and control the core but the core must not depend on it.

No GUI framework is selected by this specification.

---

## 11. Initial Implementation Sequence

The first implementation shall deliberately avoid building the final architecture all at once.

### V0 — Minimal physical core

Implement in this order:

1. `Vector2`;
2. `Body`;
3. a two-body scenario;
4. Newtonian gravitational interaction;
5. acceleration calculation;
6. Euler integration;
7. verification of observed behavior.

The goal of V0 is not visual polish. It is to establish that the basic physics and numerical update loop are understood and working.

### V1 — From two bodies to a usable simulator

Expand the concrete core to include the necessary subset of:

- N-body systems;
- fixed bodies;
- center of mass;
- collision detection;
- perfectly inelastic merging;
- trajectory history;
- configurable softening.

### V2 — Visualization

Add graphical visualization only after the core can run independently.

The GUI should expose simulation state rather than own the simulation logic.

### V3 — Laboratory behavior

Evolve the simulator from a fixed implementation into a configurable laboratory:

- enable/disable supported effects;
- change relevant parameters;
- add a second integrator;
- generalize only the components that now have multiple concrete implementations;
- add external gravity where useful;
- add procedural scenario generation.

### V4 — Performance experiments

After correctness, observability and flexibility are established:

- compare `double` and `float`;
- profile real bottlenecks;
- investigate SIMD;
- investigate multithreading.

Optimizations should be driven by measurement, not assumed bottlenecks.

---

## 12. Verification and Acceptance

A feature should not be considered complete merely because it produces plausible animation.

Minimum verification targets include:

### 12.1 Vector mathematics

Basic `Vector2` operations must produce expected mathematical results within floating-point tolerance.

### 12.2 Two-body gravity

For a controlled two-body configuration, force/acceleration direction and magnitude must agree with the implemented Newtonian equations within floating-point tolerance.

### 12.3 Fixed bodies

A fixed body must remain stationary while continuing to influence applicable non-fixed bodies.

### 12.4 Merge conservation

A perfectly inelastic merge must conserve total mass and linear momentum within floating-point tolerance.

### 12.5 Center of mass

Known configurations must produce the analytically expected center of mass.

### 12.6 Integrator comparison

When a second integrator is introduced, the project should make numerical differences observable rather than hiding them behind a common interface.

---

## 13. Design Principles

1. **Physics first.** A rendering bug must not be able to become a physics rule.
2. **Core independent of presentation.** The simulation exists without the GUI.
3. **Concrete before abstract.** Build the first working version directly; abstract after a second real implementation creates the need.
4. **Measure before optimize.** `float`, SIMD and threads are experiments based on measured behavior.
5. **Observable behavior.** The project exists to make gravitational and numerical behavior understandable.
6. **Configurability with purpose.** Options exist to support experiments, not merely to maximize the number of settings.

---

## 14. Open Decisions

The following decisions are intentionally unresolved and must not be silently assumed by the implementation:

- exact gravitational-softening equation;
- default softening value;
- merged-body radius rule;
- exact representation of external gravity;
- procedural-generation distributions and controls;
- trajectory-history storage policy;
- second numerical integrator;
- GUI framework;
- build system and testing framework;
- eventual structure used to configure or serialize simulation scenarios.

When one of these decisions becomes necessary, the simplest implementation that satisfies the current project stage should be preferred.

---

## 15. Change Policy

This document is a baseline, not a frozen contract.

A change should be recorded here when it modifies:

- project scope;
- observable simulator behavior;
- physical assumptions;
- numerical assumptions;
- core architectural boundaries;
- an explicit requirement.

Small implementation details that do not alter those items do not require a specification update.

---

## 16. Requirement Summary

| Area | Baseline decision |
|---|---|
| Project type | Personal gravitational simulation laboratory |
| Language | C++20 |
| Dimensions | 2D |
| Physics | Newtonian gravity |
| Interaction | N-body |
| Units | SI |
| Numeric baseline | `double` |
| Initial integrator | Euler |
| Bodies | Mass + radius + dynamic state |
| Collisions | Detection + perfectly inelastic merge |
| Softening | Configurable and disableable |
| Fixed bodies | Supported |
| External gravity | Planned |
| Procedural generation | Planned |
| Trajectories | Planned/supported by core history |
| GUI | After core; framework undecided |
| Core dependency on GUI | Forbidden |
| `float` | Later comparison experiment |
| SIMD | Later optimization |
| Multithreading | Later optimization |
| Architecture policy | Concrete first; abstract on demonstrated need |

