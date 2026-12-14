# Graviton Roadmap

The [specification](SPEC.md) defines the physical and numerical requirements. Portable CPU SIMD with runtime dispatch remains the primary performance goal. A graphical frontend can develop independently as a client of the headless core.

## 0. N-body core with explicit Euler

**Complete.** The reusable `graviton_core` static library advances a collection of bodies with direct O(N²) gravity and explicit Euler, computing accelerations before updating state. It validates inputs and preserves state when the tested coincident-center error occurs. The `graviton` console client demonstrates three bodies. CTest runs the [native test suite](../tests/simulation_tests.cpp).

### Automated test groups

1. Free body.
2. Two bodies.
3. Three symmetric bodies.
4. Invalid masses.
5. Invalid time steps.
6. Invalid positions.
7. Invalid velocities.
8. Coincident centers.
9. State preservation after the coincident-center exception.

### Acceptance criteria

- One free body keeps its velocity and advances by `velocity * dt`.
- Two bodies accelerate toward each other with the magnitudes predicted by Newtonian gravity.
- Three equal masses initially at rest at `-L`, `0`, and `+L` have zero acceleration at the center. Each outer body accelerates inward with magnitude `5 * G * m / (4 * L^2)`. At the end of the first explicit Euler step, the positions are unchanged and the outer velocities have changed.
- The same reusable step passes all three checks. The console demonstration still runs through that step.

## 1. Diagnostics and integrators

**Active.** Implement the following tasks in order, starting with center of mass.

1. Center of mass.
2. Linear momentum.
3. Angular momentum.
4. Kinetic, gravitational potential, and total energy.
5. Semi-implicit Euler.
6. Integrator selection.
7. Velocity Verlet.
8. Orbital verification, numerical convergence, and conservation diagnostics.

**Complete when** all three methods run the same circular two-body case, time-step refinement yields the [expected convergence orders](SPEC.md#verification) over a common interval, and energy can be tracked over several orbits. Make Velocity Verlet the default once these checks pass.

## 2. Configurable physics

Implement Plummer softening first, then fixed bodies and uniform external acceleration. Add body radii, discrete contact detection, and perfectly inelastic merging for mobile bodies. Expose the settings through the core configuration.

**Complete when** each effect has a repeatable check. Cover a fixed body that remains in place while attracting a mobile body, the uniform field, softening at small separations, and a merge that matches the specified mass, momentum, and radius. Use the softened potential for energy diagnostics in softened scenarios.

## 3. Reproducible scenarios and baseline benchmarks

Add seeded scenario generation and configurable trajectory sampling. In a Release build, measure the gravity calculation and the full simulation step separately. Start with N = 128, 512, 2,048, and 8,192. Disable terminal output and trajectory sampling during timed runs. Record median times across repeated runs, the compiler and flags, the hardware, and the exact input and integration settings.

**Complete when** another run with the same inputs and settings reproduces the baseline within normal timing variation, and profiling shows how much of a step is spent on gravity for each scenario size.

## 4. SIMD and runtime CPU dispatch

Follow the [SIMD and dispatch requirements](SPEC.md#cpu-simd-and-runtime-dispatch) for gravity evaluation. Inspect compiler vectorization reports, then measure whether separate contiguous arrays for the x coordinates, y coordinates, and masses improve the calculation. Evaluate explicit SIMD where profiling indicates room for improvement. [GCC vectorization diagnostics](https://gcc.gnu.org/onlinedocs/gcc-15.1.0/gcc/Developer-Options.html) · [MSVC vectorization diagnostics](https://learn.microsoft.com/en-us/cpp/build/reference/qvec-report-auto-vectorizer-reporting-level)

### Implementation order

1. Retain the scalar `double` reference, record the portable x86-64 baseline, and establish a common gravity-kernel contract when a second implementation is introduced.
2. Measure compiler autovectorization and memory-layout changes against the baseline.
3. Implement and verify an explicit AVX2 gravity kernel. Evaluate an AVX-512 kernel under the same conditions. Keep additional variants such as explicit SSE2 only when justified by measurements.
4. Isolate ISA-specific compilation settings in CMake for GCC and MSVC. Keep startup, dispatch, and fallback compatible with the baseline.
5. Implement CPU/OS feature detection (CPUID and, when applicable, OSXSAVE/XGETBV), one-time runtime selection, backend reporting, and a safe explicit override for verification and benchmarks.
6. Test dispatch, fallback, numerical equivalence, and binary compatibility. Compare supported kernels and use the results to establish the automatic selection policy.

### Acceptance criteria

- Every enabled kernel agrees with the scalar reference within the specified tolerances for accelerations and short runs, including partial SIMD blocks, softening, self-interaction exclusion, and the specified coincident-center error behavior.
- The portable executable starts and runs without AVX2 or AVX-512, selects only supported kernels, and falls back safely. Synthetic feature tests include missing OS state support. A baseline-compatible CPU or feature-masked environment verifies actual execution. Record tested environments and any compatibility gaps.
- Supported backends can be selected explicitly and reported. Unsupported overrides are rejected before executing their instructions.
- Report speedups against both the scalar control and the normal Release build using the same inputs and precision. Record hardware, ISA, compiler flags, selected kernel, and numerical error. Retain specialized kernels based on measured value, not vector width alone.

**Complete when** the numerical, dispatch, portability, and benchmarking criteria pass. CUDA and multithreading remain separate optional experiments.

## 5. Optional performance experiments

- **CPU multithreading.** Distribute target-body acceleration calculations across threads. Verify the results against the scalar reference and report how performance changes with thread count and body count.
- **CUDA.** Validate a gravity-only GPU calculation in `double` against the CPU reference. To measure a GPU simulation, keep its state on the device for multiple steps and report both kernel time and end-to-end time including transfers. Report the sizes and conditions under which CUDA is faster, if any. [CUDA N-body example](https://developer.nvidia.com/gpugems/gpugems3/part-v-physics-simulation/chapter-31-fast-n-body-simulation-cuda) · [CUDA best practices](https://docs.nvidia.com/cuda/cuda-c-best-practices-guide/index.html)
- **Reduced precision.** Compare `float` with `double` on the same scenarios and report error, runtime, and memory separately from the backend comparison.
