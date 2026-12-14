# Contributing to Graviton

Start with the [current implementation](README.md#current-status). Use the [roadmap](docs/ROADMAP.md) to find the next task and its acceptance criteria, then check the [specification](docs/SPEC.md) for the relevant physical and numerical requirements.

## Development environment

The shared Windows presets require CMake 3.21 or newer, Ninja, and a C++20 compiler. CTest comes with CMake. Choose the toolchain for the preset you intend to use.

- **GCC** uses MinGW-w64. Make `g++` and `ninja` available on `PATH`.
- **MSVC** uses Visual Studio or Build Tools with the C++ toolchain and Windows SDK. Start an x64 developer shell so `cl`, the linker, headers, and libraries come from the same environment. The preset relies on that shell or an IDE to set up x64.

Follow the [build and run instructions](README.md#build-and-run-on-windows) for your first build. No external test framework is required. `clang-format` is optional.

## Repository structure and boundaries

| Location | Responsibility |
|---|---|
| [include/](include) | Public declarations and data types. `Body` holds mass, position, and velocity. `Vector2` represents planar vectors. |
| [src/vector2.cpp](src/vector2.cpp) and [src/physics.cpp](src/physics.cpp) | Vector operations and pairwise Newtonian force and acceleration. |
| [src/integrator.cpp](src/integrator.cpp) and [src/simulation.cpp](src/simulation.cpp) | Explicit Euler updates, input validation, and accumulation of accelerations for the full system. |
| [src/main.cpp](src/main.cpp) | Scenario setup, stepping loop, console output, and error reporting for `graviton`. |
| [tests/simulation_tests.cpp](tests/simulation_tests.cpp) | Native test cases and the `graviton_tests` runner. |
| [docs/](docs) | Technical requirements, milestone priorities, and the Portuguese build guide. |

The vector, physics, integrator, and simulation modules form the `graviton_core` static library. Both executables link it. Keep physics and integration in the library so tests and future clients can use the same step without a GUI. Clients control input, rendering, and presentation timing.

Use SI units and keep scalar `double` as the numerical reference. Preserve the [step contract](docs/SPEC.md#current-validation-and-exception-behavior) when changing the core. Keep components independently testable and introduce shared interfaces when additional implementations justify them. Profile before optimizing. Use the standard library where practical and obtain explicit approval before adding an external dependency.

## Coding conventions

- Write portable C++20 with compiler extensions disabled. Keep public types and function declarations in `include/*.hpp` and function implementations in `src/*.cpp`. Use unnamed namespaces for helpers private to a translation unit.
- Use `PascalCase` for types and aliases (`Body`, `Vector2`, `TestFunction`). Prefer `snake_case` for new functions, parameters, fields, and local variables (`step_euler`, `time_step`). Keep established mathematical symbols such as `G` and `dt`.
- Indent with four spaces, including inside namespaces. Put opening braces on the same line as the declaration or control statement. Use a space after control keywords and write calls as `step_euler(bodies, dt)`.
- Write short English comments immediately above the declaration or definition they describe. Document preconditions and non-obvious behavior. For Boolean test helpers, describe what a true result means.
- Follow [.clang-format](.clang-format) for new code. It sets a four-space continuation indent and no fixed column limit. Wrap long expressions for readability and keep unrelated formatting out of the diff.

## C++ includes

Follow Include What You Use (IWYU). Each source and header directly includes the headers that declare the names it uses. Remove unused and duplicate includes. Start project headers with `#pragma once` and make each compile as the only include in a translation unit.

Sort alphabetically within each group using case-sensitive ordering. Omit empty groups and separate adjacent groups with exactly one blank line.

1. The source file's matching header, when present, in double quotes.
2. C standard library headers and their C++ equivalents in angle brackets, such as `<cmath>` and `<cstddef>`.
3. Native C++ standard library headers in angle brackets, such as `<algorithm>` and `<vector>`.
4. Third-party headers in angle brackets.
5. Other project headers in double quotes.

Prefer C++ wrappers such as `<cmath>` over legacy C headers such as `<math.h>`.

For example, [src/physics.cpp](src/physics.cpp) uses `Body` and `Vector2` directly, even though its matching header also includes their declarations.

```cpp
#include "physics.hpp"

#include <stdexcept>

#include "body.hpp"
#include "vector2.hpp"
```

The formatter matches the source basename and uses explicit lists for C library headers and native C++ standard headers. It treats other angle-bracket includes as third-party headers. Update the appropriate list when adopting an unlisted standard header. Review direct dependencies separately.

To format just the include block, select a line containing an include. For example, run `clang-format --sort-includes --lines=1:1 -i src/physics.cpp`. Adjust the line number for a leading comment or `#pragma once` and review the diff.

## CMake and Ninja

[CMakeLists.txt](CMakeLists.txt) defines targets, source lists, public include paths, and compiler options. [CMakePresets.json](CMakePresets.json) pairs each configure preset with a build preset of the same name. Use `cmake --list-presets` to list configurations.

Shared build presets do not set a job count. To choose one locally, pass `--parallel 4` to `cmake --build` or set `CMAKE_BUILD_PARALLEL_LEVEL` in your environment. Without a local setting, the native build tool chooses its default.

Configure once per compiler and build type. After a source edit, rebuild the affected targets before running CTest. For a quick check of the core and its tests in an existing GCC Debug build, run the following from the repository root.

```powershell
cmake --build --preset gcc-debug --target graviton_tests
ctest --test-dir cmake-build-debug-gcc --output-on-failure
```

Build the full preset to cover the console application too. Keep generated files and personal `CMakeUserPresets.json` settings out of version control. Preserve the shared warning settings and portable baseline. The [CMake and Ninja guide](docs/GUIA_CMAKE_GRAVITON.md) explains cache recovery and target selection in Portuguese.

## Testing and validation

Build and run the relevant tests after changing code. Choose configurations that exercise the change. For changes affecting both compilers or build modes, check the applicable [Debug and Release presets](README.md#build-and-run-on-windows). Report warnings, failures, and any configurations you could not verify.

- **Test discovery.** `BUILD_TESTING` defaults to `ON`. If CTest finds no tests, check the build directory, reconfigure with `cmake --preset gcc-debug -DBUILD_TESTING=ON` for GCC Debug, and rebuild. Use the matching preset for other configurations.
- **Results.** One CTest entry runs the [test groups](docs/ROADMAP.md#0-n-body-core-with-explicit-euler). Use `ctest --test-dir cmake-build-debug-gcc -V` to see each result. A failed group makes the executable return a nonzero status.
- **Behavior changes.** Add or update a focused case in the native runner and register it in the `TestCase` list. Prefer analytical expectations and the [numerical comparison rules](docs/SPEC.md#verification). Check the expected exception category and any applicable state guarantees.
- **Header changes.** Compile a small translation unit containing only the header. For example, in PowerShell with MinGW-w64, run `'#include "simulation.hpp"' | g++ -std=c++20 -I include -x c++ -fsyntax-only -`.

## Documentation maintenance

Update the relevant document when behavior, a technical decision, or milestone status changes. Keep [README.md](README.md) focused on what runs today and how to run it. Record technical requirements and decision changes in the [specification](docs/SPEC.md) and progress against acceptance criteria in the [roadmap](docs/ROADMAP.md).

Keep development conventions here and [agent instructions](AGENTS.md) concise. When build or test commands change, check the README examples and the Portuguese guide together. Write project documentation in English except for that guide. Review relative links and heading anchors after moving or renaming sections.
