# Graviton

Graviton is a C++20 N-body simulator for two-dimensional Newtonian gravity. You can use its headless core independently of the console demonstration.

## Current status

**Milestone 0 is complete.** The `graviton_core` static library uses SI units, scalar `double` arithmetic, direct O(N²) gravity, and explicit Euler integration. [`step_euler`](include/simulation.hpp) validates the inputs and computes all accelerations before updating any body. If gravity evaluation detects coincident centers, the step throws an exception and leaves the bodies unchanged.

The `graviton` console application prints the positions and velocities of three equal masses before each of two steps. The `graviton_tests` executable checks the same core through CTest.

**Planned work.** [Milestone 1](docs/ROADMAP.md#1-diagnostics-and-integrators) starts with center of mass and adds conservation diagnostics and integrator comparisons. Later work covers configurable physics, reproducible scenarios, benchmarks, and portable SIMD acceleration with runtime CPU dispatch. CPU multithreading and CUDA are optional experiments.

## Build and run on Windows

Install CMake 3.21 or newer, Ninja, and a C++20 compiler. Run the commands for your toolchain from the repository root. Each preset has its own build directory.

CTest reports one registered test, `graviton_tests`. For individual results or help enabling tests, see [testing and validation](CONTRIBUTING.md#testing-and-validation).

### GCC with MinGW-w64

Make sure `g++` and `ninja` are on your `PATH`.

```powershell
cmake --preset gcc-debug
cmake --build --preset gcc-debug
ctest --test-dir cmake-build-debug-gcc --output-on-failure
.\cmake-build-debug-gcc\graviton.exe

cmake --preset gcc-release
cmake --build --preset gcc-release
ctest --test-dir cmake-build-release-gcc --output-on-failure
.\cmake-build-release-gcc\graviton.exe
```

### MSVC

Use an x64 developer shell from Visual Studio or its Build Tools with Ninja available.

```powershell
cmake --preset msvc-debug
cmake --build --preset msvc-debug
ctest --test-dir cmake-build-debug-msvc --output-on-failure
.\cmake-build-debug-msvc\graviton.exe

cmake --preset msvc-release
cmake --build --preset msvc-release
ctest --test-dir cmake-build-release-msvc --output-on-failure
.\cmake-build-release-msvc\graviton.exe
```

## Documentation

| Document | Use it to |
|---|---|
| [Contributing](CONTRIBUTING.md) | Set up a development environment, follow the C++ conventions, and validate changes. |
| [Specification](docs/SPEC.md) | Check the physical model, numerical rules, and architectural requirements. |
| [Roadmap](docs/ROADMAP.md) | Find the next task and the acceptance criteria for each milestone. |
| [CMake and Ninja guide](docs/GUIA_CMAKE_GRAVITON.md) (Portuguese) | Understand the presets, build individual targets, and troubleshoot configuration problems. |
| [Agent instructions](AGENTS.md) | Check the working rules for coding agents. |
