# Agent instructions

## Before editing

Read the [README](README.md), [specification](docs/SPEC.md), [roadmap](docs/ROADMAP.md), and [contributor guide](CONTRIBUTING.md) before making relevant changes. Check the current implementation and working tree. Follow the milestone sequence unless explicitly directed otherwise. Keep the diff focused on the request and preserve unrelated work.

## Implementation

- Keep the simulation core independent of graphical interfaces. Follow the [component boundaries](CONTRIBUTING.md#repository-structure-and-boundaries).
- Preserve SI units and scalar `double` as the numerical reference. Prioritize physical correctness, numerical accuracy, testability, and portability. Use measurements to justify performance changes.
- Keep designs concrete until additional implementations justify an abstraction. Avoid speculative optimization and unnecessary layers. Obtain explicit authorization before adding external dependencies.
- Follow the [C++ conventions](CONTRIBUTING.md#coding-conventions) and [include order](CONTRIBUTING.md#c-includes). Order the corresponding source header, C library headers and C++ wrappers, native C++ standard headers, third-party headers, and internal headers in separate groups. Prefer C++ wrappers over legacy C headers. Include direct dependencies in each file and keep headers self-contained. Never rely on transitive includes.

## Before finishing

Build and run [relevant tests](CONTRIBUTING.md#testing-and-validation) after code changes. Update the [affected documentation](CONTRIBUTING.md#documentation-maintenance) when implemented behavior, technical decisions, or milestone status changes. Review the final diff and report what changed, checks performed, assumptions, unresolved issues, and any limits on verification.
