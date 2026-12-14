# Graviton

Graviton is a 2D Newtonian gravity simulator written in C++20. It is a personal project for exploring orbital dynamics, comparing numerical integrators, and studying portable, hardware-adaptive high-performance computing through SIMD acceleration of the N-body gravity calculation.

## Current status

Milestone 0 is complete. `graviton_core` is a reusable, headless static library that advances N bodies in two dimensions using Newtonian gravity, `double` precision, SI units, and explicit Euler integration. Its direct gravity calculation takes O(N²) work per step and evaluates all accelerations before updating the bodies.

The step validates inputs and reports invalid values or coincident centers through exceptions. If a coincident-center error occurs during acceleration calculation, the input state is preserved. The `graviton` console executable demonstrates a three-body scenario. The native `graviton_tests` executable runs nine test groups and is registered with CTest when `BUILD_TESTING` is enabled (the default).

Milestone 1 covers diagnostics and additional integrators. Configurable physical effects, reproducible scenarios, benchmarking, SIMD, runtime dispatch, multithreading, CUDA, and a graphical frontend are planned; see the [roadmap](docs/ROADMAP.md).

## Performance goals

The core will retain a scalar `double` reference and evaluate compiler autovectorization, explicit SIMD, and runtime CPU dispatch. The goal is to distribute a baseline-compatible x86-64 executable that selects a supported, benchmark-justified gravity kernel at runtime without requiring AVX2 or AVX-512 on every machine. Numerical accuracy and compatibility take priority over peak throughput. CPU multithreading and CUDA remain optional follow-on experiments.

These are planned capabilities.

## Build and run on Windows

Install CMake 3.21 or newer, Ninja, and either GCC through MinGW-w64 or MSVC through Visual Studio or its Build Tools. Run the commands from the repository root.

### GCC with MinGW-w64

Make sure `g++` and `ninja` are available on your `PATH`.

```powershell
cmake --preset gcc-release
cmake --build --preset gcc-release
ctest --test-dir cmake-build-release-gcc --output-on-failure
.\cmake-build-release-gcc\graviton.exe
```

### MSVC

Run the commands from an x64 Visual Studio developer shell with Ninja available.

```powershell
cmake --preset msvc-release
cmake --build --preset msvc-release
ctest --test-dir cmake-build-release-msvc --output-on-failure
.\cmake-build-release-msvc\graviton.exe
```

For Debug, use the corresponding compiler environment and commands:

```powershell
cmake --preset gcc-debug
cmake --build --preset gcc-debug
ctest --test-dir cmake-build-debug-gcc --output-on-failure

cmake --preset msvc-debug
cmake --build --preset msvc-debug
ctest --test-dir cmake-build-debug-msvc --output-on-failure
```

Run `cmake --list-presets` to list configurations. CTest reports one registered test, `graviton_tests`, which runs all nine groups. Use `-DBUILD_TESTING=ON` during configuration if tests were previously disabled in the build cache.

## Documentation

| Document | Contents |
|---|---|
| [Specification](docs/SPEC.md) | Requirements, physical model, numerical methods, and core boundaries |
| [Roadmap](docs/ROADMAP.md) | Next task, implementation order, and acceptance criteria |
| [CMake and Ninja guide](docs/GUIA_CMAKE_GRAVITON.md) (Portuguese) | Presets, build flags, and troubleshooting |
