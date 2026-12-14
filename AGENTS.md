# Agent instructions

When creating or modifying C++ files, follow the include convention in [CONTRIBUTING.md](CONTRIBUTING.md#c-includes): corresponding source header first, then standard library, third-party, and project headers; separate nonempty groups with one blank line and sort each group alphabetically. Use angle brackets for standard and third-party headers and double quotes for project headers.

Include direct dependencies, remove unused and duplicate includes, and ensure every header is self-contained. Do not rely on transitive includes. Keep `.clang-format` include categories consistent with the convention, updating its standard header list when necessary. Review formatter output and run relevant builds and tests.
