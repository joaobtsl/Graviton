# Graviton

Graviton is a 2D Newtonian gravity simulator written in C++20. It is a personal project for exploring orbital dynamics, comparing numerical integrators, and measuring how SIMD affects the cost of computing gravity between many bodies.

## Current status

The console prototype runs a built-in two-body scenario with explicit Euler integration. Its gravity loop sums the contributions from the body collection before advancing positions and velocities. The program prints sampled positions and velocities, followed by the final distance between the two bodies.

The first milestone is to expose that simulation step as a reusable core and verify it with one-, two-, and three-body cases. The core is designed to run independently so that a graphical frontend can use it as a separate application.

## Build and run on Windows

Install CMake 3.21 or newer, Ninja, and either GCC through MinGW-w64 or MSVC through Visual Studio or its Build Tools. Run the commands from the repository root.

### GCC with MinGW-w64

Make sure `g++` and `ninja` are available on your `PATH`.

```powershell
cmake --preset gcc-release
cmake --build --preset gcc-release
.\cmake-build-release-gcc\graviton.exe
```

### MSVC

Run the commands from an x64 Visual Studio developer shell with Ninja available.

```powershell
cmake --preset msvc-release
cmake --build --preset msvc-release
.\cmake-build-release-msvc\graviton.exe
```

The `gcc-debug` and `msvc-debug` presets build with debug settings. Run `cmake --list-presets` to list the available configurations.

## Documentation

| Document | Contents |
|---|---|
| [Specification](docs/SPEC.md) | Requirements, physical model, numerical methods, and core boundaries |
| [Roadmap](docs/ROADMAP.md) | Next task, implementation order, and acceptance criteria |
| [CMake and Ninja guide](docs/GUIA_CMAKE_GRAVITON.md) (Portuguese) | Presets, build flags, and troubleshooting |
