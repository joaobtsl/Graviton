# Graviton Roadmap

The first usable version is a headless N-body simulator with explicit Euler. The primary performance milestone is CPU SIMD. The [specification](SPEC.md) defines the physical and numerical behavior. The graphical frontend can progress independently once it can call the core.

## 0. N-body core with explicit Euler

**In progress.** The [console prototype](../src/main.cpp) accumulates gravity over a body collection and advances it with explicit Euler. The demonstration initializes two bodies and prints their final separation.

**Next task.** Extract the simulation step from `main.cpp` into the core. Pass the body collection and time step in, and keep scenario setup and output in the executable. Compute all accelerations from the same positions before updating the bodies. Apply the [minimum input rules](SPEC.md#state-and-gravity).

### Acceptance criteria

- One free body keeps its velocity and advances by `velocity * dt`.
- Two bodies accelerate toward each other with the magnitudes predicted by Newtonian gravity.
- Three equal masses initially at rest at `-L`, `0`, and `+L` have zero acceleration at the center. Each outer body accelerates inward with magnitude `5 * G * m / (4 * L^2)`. At the end of the first explicit Euler step, the positions are unchanged and the outer velocities have changed.
- The same reusable step passes all three checks. The console demonstration still runs through that step.

## 1. Diagnostics and integrators

Add center of mass, energy, linear momentum, and angular momentum measurements. Implement semi-implicit Euler, then Velocity Verlet. Expose integrator selection after the second implementation.

**Complete when** all three methods run the same circular two-body case, the time-step refinement yields the expected orders over a common interval, and energy can be tracked over several orbits. Make Velocity Verlet the default once these checks pass.

## 2. Configurable physics

Implement Plummer softening first, then fixed bodies and uniform external acceleration. Add body radii, discrete contact detection, and perfectly inelastic merging for mobile bodies. Expose the settings through the core configuration.

**Complete when** each effect has a repeatable check. Cover a fixed body that remains in place while attracting a mobile body, the uniform field, softening at small separations, and a merge that matches the specified mass, momentum, and radius. Use the softened potential for energy diagnostics in softened scenarios.

## 3. Reproducible scenarios and baseline benchmarks

Add seeded scenario generation and configurable trajectory sampling. In a Release build, measure the gravity calculation and the full simulation step separately. Start with N = 128, 512, 2,048, and 8,192. Disable terminal output and trajectory sampling during timed runs. Record median times across repeated runs, the compiler and flags, the hardware, and the exact input and integration settings.

**Complete when** another run with the same inputs and settings reproduces the baseline within normal timing variation, and profiling shows how much of a step is spent on gravity for each scenario size.

## 4. SIMD on the CPU

Start with the gravity calculation. Inspect compiler vectorization reports, then measure whether separate contiguous arrays for the x coordinates, y coordinates, and masses improve the calculation. Evaluate explicit SIMD where profiling indicates room for improvement. [GCC vectorization diagnostics](https://gcc.gnu.org/onlinedocs/gcc-15.1.0/gcc/Developer-Options.html) · [MSVC vectorization diagnostics](https://learn.microsoft.com/en-us/cpp/build/reference/qvec-report-auto-vectorizer-reporting-level)

**Complete when** the vectorized calculation agrees with the scalar reference within the specified tolerances for accelerations and short runs, including a body count that leaves a partial SIMD block. Report speedups against both the scalar control and the normal Release build using the same inputs and precision.

## 5. Optional performance experiments

- **CPU multithreading.** Distribute target-body acceleration calculations across threads. Verify the results against the scalar reference and report how performance changes with thread count and body count.
- **CUDA.** Validate a gravity-only GPU calculation in `double` against the CPU reference. To measure a GPU simulation, keep its state on the device for multiple steps and report both kernel time and end-to-end time including transfers. Report the sizes and conditions under which CUDA is faster, if any. [CUDA N-body example](https://developer.nvidia.com/gpugems/gpugems3/part-v-physics-simulation/chapter-31-fast-n-body-simulation-cuda) · [CUDA best practices](https://docs.nvidia.com/cuda/cuda-c-best-practices-guide/index.html)
- **Reduced precision.** Compare `float` with `double` on the same scenarios and report error, runtime, and memory separately from the backend comparison.
