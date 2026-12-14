# Graviton Specification

**Revision 0.5.0 · 2026-12-13**

The [README](../README.md) describes what runs today. This specification defines the core's behavior and technical requirements across milestones. The [roadmap](ROADMAP.md) sets the implementation order and acceptance criteria.

## Scope

**Implemented in Milestone 0.** The headless core advances a caller-supplied collection of bodies with direct Newtonian gravity and explicit Euler integration. Positions and velocities lie in a plane. Gravity follows the inverse-square law, and orbits arise from the initial conditions and equations of motion.

**Planned.** Later milestones add numerical diagnostics, selectable integrators, optional physical effects, reproducible scenarios, and trajectory sampling. The primary performance goals are SIMD acceleration of gravity and portable runtime CPU dispatch. CPU multithreading and CUDA are optional experiments.

## Functional requirements

The current core covers the basic state and integration requirements in FR-001 through FR-006. The [step interface](../include/simulation.hpp) accepts the bodies and time step for each call (FR-016). A persistent simulation clock, fixed-body flags, radii, broader configuration, and the capabilities in FR-007 through FR-015 and FR-017 are planned.

| ID | Requirement |
|---|---|
| FR-001 | Represent position, velocity, and acceleration as two-dimensional vectors. |
| FR-002 | Represent each body with mass, position, and velocity. Add the fixed-body flag and collision radius when the corresponding effects are introduced. |
| FR-003 | Advance a collection of N bodies, with its size limited by available computing resources. |
| FR-004 | Accumulate each body's gravitational acceleration from the other bodies using a common snapshot for each force evaluation. |
| FR-005 | Advance simulation time in discrete steps of configurable duration. |
| FR-006 | Provide explicit Euler as the first integrator and retain it for comparison. |
| FR-007 | Allow a fixed body to exert gravity while its position stays fixed. |
| FR-008 | Detect contact at sampled positions from body centers and physical radii. |
| FR-009 | Merge colliding mobile bodies when enabled, conserving mass and linear momentum within floating-point tolerance. |
| FR-010 | Expose center of mass and diagnostics for energy, linear momentum, and angular momentum. |
| FR-011 | Sample position history at a configurable interval for trajectory analysis or display. |
| FR-012 | Provide configurable gravitational softening, with zero softening as the default. |
| FR-013 | Provide an optional uniform external acceleration. |
| FR-014 | Generate repeatable initial conditions from a seed and scenario parameters. |
| FR-015 | Allow supported physical effects to be selected independently where their models permit it. |
| FR-016 | Accept initial conditions and simulation parameters through the core interface. |
| FR-017 | Allow the integrator to be selected and compared on the same initial conditions. |

## Physical model

### State and gravity

Use SI units internally and apply the [step input requirements](#current-validation-and-exception-behavior). For each force evaluation, all positions come from the same simulation state. For target body `i` and source body `j`, let `d_ij = x_j - x_i`. Sum the contributions below over `j != i` to obtain the acceleration of `i`.

```text
a_ij = G * m_j * d_ij / (dot(d_ij, d_ij) + epsilon^2)^(3/2)
```

Use `G = 6.67430e-11` m³ kg⁻¹ s⁻². Direct evaluation takes O(N²) work. The current [gravity calculation](../src/physics.cpp) implements the unsoftened case (`epsilon = 0`) by computing force and dividing by the target mass. A computed separation of zero signals a domain error.

### Configurable physics (planned)

Milestone 2 adds finite, nonnegative `epsilon` in meters. Zero remains the default. Positive values apply [Plummer softening](https://developer.nvidia.com/gpugems/gpugems3/part-v-physics-simulation/chapter-31-fast-n-body-simulation-cuda).

Fixed bodies contribute to the acceleration of mobile bodies and retain their positions. When enabled, uniform external acceleration adds the same vector to the acceleration of each mobile body.

### Collisions and merging (planned)

Bodies with a physical radius are modeled as disks for contact detection. Two disks touch or overlap when the distance between their centers is at most the sum of their radii. The first collision model uses discrete detection, so short contacts can be missed between samples.

The initial merge rule applies to two mobile bodies. The result is placed at their mass-weighted center, with velocity equal to their total momentum divided by their total mass. The new radius preserves the sum of the two disk areas.

```text
m = m_1 + m_2
x = (m_1 * x_1 + m_2 * x_2) / m
v = (m_1 * v_1 + m_2 * v_2) / m
r = sqrt(r_1^2 + r_2^2)
```

The merge is perfectly inelastic. Document the contact sampling and simultaneous-contact rules before completing Milestone 2.

## Numerical model

Use a fixed, configurable time step `dt` in seconds for each run. The caller currently supplies `dt` on each invocation. Store the physical state, physical constants, time, and acceleration sums in `double`. Keep the scalar CPU implementation in `double` as the reference for optimization and precision experiments. A `float` experiment must measure numerical error alongside runtime and memory use.

### Integrators

| Implementation order | Integrator | Update rule | Global order on smooth problems |
|---|---|---|---|
| 1 | Explicit Euler | Update position with the velocity at the beginning of the step and update velocity with the acceleration at that same state. | 1 |
| 2 | Semi-implicit Euler | Update velocity first, then use the new velocity to update position. | 1 |
| 3 | Velocity Verlet | Use the initial acceleration to advance position, reevaluate acceleration at the new positions, and update velocity using the average of the two accelerations. | 2 |

Explicit Euler is currently the only implemented integrator. Milestone 1 adds integrator selection after semi-implicit Euler. Velocity Verlet becomes the default once the [Milestone 1 checks](ROADMAP.md#1-diagnostics-and-integrators) pass. If acceleration is reused between Verlet steps, invalidate it when positions, sources, or force parameters change outside normal integration. [Update rules and convergence order](https://fab.cba.mit.edu/classes/864.23/people/Erik/verlet-integration/) · [Long-time behavior of Störmer–Verlet](https://www.math.mcgill.ca/gantumur/docs/down/gniverlet.pdf)

## Core architecture and build requirements

| ID | Requirement |
|---|---|
| NFR-001 | Require C++20. |
| NFR-002 | Use meters, kilograms, and seconds in the core. Presentation layers may convert units for display. |
| NFR-003 | Treat scalar `double` as the numerical reference. |
| NFR-004 | Evaluate reduced precision as a separate experiment with its own accuracy and performance results. |
| NFR-005 | Build and verify the core independently of any GUI. |
| NFR-006 | Establish analytical checks and benchmark baselines before optimizing. |
| NFR-007 | Start with concrete implementations. Introduce shared abstractions as additional implementations justify them. |
| NFR-008 | Profile the CPU baseline before adding SIMD. Evaluate multithreading and CUDA as optional extensions. |
| NFR-009 | Use CMake and Ninja with shared Debug and Release presets for GCC through MinGW-w64 and MSVC on Windows. Keep build output out of version control. |
| NFR-010 | Enable strong, nonfatal compiler warnings in the baseline build. Reserve fast-math, native ISA tuning, and LTO for explicit experiments with measured numerical and portability effects. |
| NFR-011 | Target the Windows x86-64 baseline (x86-64-v1, including SSE2) for the portable CPU executable. Do not require AVX or newer extensions for startup, dispatch, or the fallback. |
| NFR-012 | Retain the scalar double-precision reference and expose equivalent gravity kernels through a common internal contract. Select a supported kernel at runtime and provide a baseline-compatible fallback. |
| NFR-013 | Isolate ISA-specific code and compiler flags from the baseline build. Detect required CPU and OS features before executing an accelerated kernel. |
| NFR-014 | Make the selected backend observable and allow supported backends, including the scalar reference, to be explicitly selected for testing and benchmarking. Reject unsupported selections safely. |

### Core and clients

[`graviton_core`](../CMakeLists.txt) is a static C++20 library. Its [`step_euler` implementation](../src/simulation.cpp) updates a caller-owned `std::vector<Body>` in place. The console application `graviton` and native test executable `graviton_tests` link the library independently. Neither the step nor the tests require a GUI.

The current interface has no persistent clock or diagnostics. As the interface develops, the core owns simulation time and physics. Clients own rendering, input, and display timing. Keep gravity evaluation, integration, collision response, and diagnostics independently testable. Introduce a general integrator or backend interface when additional implementations justify it.

### Current validation and exception behavior

| Condition during `step_euler` | Exception |
|---|---|
| Nonpositive or non-finite `dt` | `std::invalid_argument` |
| Nonpositive or non-finite mass | `std::domain_error` |
| Non-finite position or velocity component | `std::invalid_argument` |
| Zero separation between distinct bodies during gravity evaluation | `std::domain_error` |

The step validates inputs, then accumulates every acceleration before writing positions or velocities. These errors therefore leave the body collection unchanged. The preservation test checks the size, masses, positions, and velocities after a coincident-center exception. Finite inputs can still produce non-finite arithmetic results.

Callers using the [gravity helpers](../include/physics.hpp) directly must satisfy their preconditions. The full input checks belong to `step_euler`.

### CPU SIMD and runtime dispatch

Milestone 4 implements the portable CPU and dispatch requirements in NFR-011 through NFR-014. The dispatch boundary is the gravity evaluation, independent of the integrator, collision model, and frontend. All CPU kernels implement the same physical model, input rules, and output contract.

- Preserve the scalar `double` implementation as the reference and safe fallback. Baseline code may use instructions available in the minimum ISA. Use a separately controlled non-vectorized build or kernel for scalar performance comparisons.
- Evaluate compiler autovectorization and memory layout first. Implement an explicit AVX2 kernel, then evaluate an AVX-512 kernel. Additional ISA variants (including an explicit SSE2 kernel) are optional and require a measured benefit. AVX-512 is not assumed to be faster than AVX2.
- On x86-64, query CPUID using compiler intrinsics or equivalent feature detection. Check supported CPUID leaves, the exact instruction subsets used by each kernel, and OSXSAVE/XGETBV for AVX-family state support. AVX and AVX2 require enabled XMM/YMM state. AVX-512 additionally requires enabled opmask and ZMM state. Check FMA and other extensions independently when required by the generated code.
- Select a compatible kernel during initialization, outside the per-interaction loop. Automatic selection follows measured performance and capability rather than vector width alone. Expose the selected kernel for diagnostics, and reject unsupported explicit overrides before execution.
- Use CMake to compile ISA-specific translation units or equivalent isolated compiler targets under GCC and MSVC. Do not apply AVX-specific flags or native ISA tuning globally to portable builds. Prevent cross-target inlining or LTO from introducing unsupported instructions into baseline paths.
- Preserve double precision, self-interaction exclusion, softening semantics, and coincident-center error behavior across kernels. Handle partial vector blocks safely. Differences from floating-point operation order or FMA are acceptable only within documented numerical tolerances. Bitwise identity is not required.

## Verification

### Current suite and numerical comparisons

With `BUILD_TESTING` enabled, CTest runs [`graviton_tests`](../tests/simulation_tests.cpp) as one test. The native C++ runner uses no external testing framework and exits with a nonzero status if any [Milestone 0 group](ROADMAP.md#0-n-body-core-with-explicit-euler) fails.

Compare numerical results using `abs(actual - reference) <= atol + rtol * abs(reference)`. Choose the absolute tolerance in the units and at the scale of the tested quantity. The current one-step position and velocity checks use `atol = 1e-15` and `rtol = 1e-12`. The comparison helper rejects non-finite values and requires both tolerances to be finite and nonnegative. State preservation uses exact field comparisons.

### Verification requirements across milestones

- Verify vector operations, attraction direction and magnitude, free motion, and a symmetric three-body case with analytical results.
- Compare integrators against the analytical solution of a circular two-body orbit over the same simulated interval at `dt`, `dt / 2`, and `dt / 4`. In the convergence regime, halving `dt` should reduce the error by roughly two for either Euler method and four for Velocity Verlet.
- For isolated systems of mobile bodies without mergers, track center of mass, linear momentum, angular momentum, and total energy as appropriate. Use a potential consistent with the selected gravity model.
- Compare accelerated backends against the scalar reference on accelerations and on short runs from identical initial conditions using the numerical comparison rule above. [Floating-point verification guidance](https://docs.nvidia.com/cuda/cuda-c-best-practices-guide/index.html)
- Exercise automatic selection and explicit backend selection. Unit-test dispatch with synthetic feature combinations (including missing OS vector-state support), and test the portable binary on a baseline-compatible CPU or environment with relevant extensions masked. Synthetic detection tests alone do not establish binary compatibility. Verify every available kernel against the scalar reference, including partial blocks, softened cases, and invalid coincident centers. Record the actual compatibility environments tested.
- Run the verification cases independently of a GUI. See the [roadmap](ROADMAP.md) for the acceptance criteria at each milestone.

## Open decisions

The simultaneous-contact policy, trajectory retention policy, and scenario persistence format will be selected when the relevant milestones need them. The frontend owns the choice of GUI framework.

## Revision history

| Revision | Date | Changes |
|---|---|---|
| 0.1.0 | 2026-08-17 | Initial project specification. |
| 0.2.0 | 2026-11-15 | Recorded the build system, compiler policy, and incremental core design. |
| 0.3.0 | 2026-11-25 | Defined the N-body minimum, numerical reference, integration sequence, and performance goals. Moved implementation milestones to the roadmap. |
| 0.4.0 | 2026-11-28 | Defined the portable x86-64 baseline, ISA-specific kernels, CPU/OS feature detection, runtime dispatch, and compatibility verification. |
| 0.5.0 | 2026-12-13 | Recorded the Milestone 0 library, validation, exception behavior, and native CTest verification. |
