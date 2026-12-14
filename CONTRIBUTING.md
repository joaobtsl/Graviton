# Contributing

## C++ includes

Include each header that directly declares a type, function, or other name used by the file. Do not depend on headers included indirectly by another header. Remove unused and duplicate includes. Headers must compile when included on their own.

Order includes in these groups, with exactly one blank line between nonempty groups and alphabetical order within each group:

1. The corresponding header of a source file, if present, in double quotes.
2. C++ standard library headers, in angle brackets.
3. Third-party headers, in angle brackets.
4. Other project headers, in double quotes.

`.clang-format` sorts and regroups includes using these categories. It recognizes the corresponding header by its matching source basename. The standard library category lists known headers explicitly; update it when adopting a standard header that is not listed. Formatting cannot determine which includes are needed or make headers self-contained: review those requirements separately.

To sort includes without reformatting entire files, run `clang-format --sort-includes --lines=N:N -i <file>`, replacing both occurrences of `N` with the line number of an include directive, and review the diff. This also applies when includes follow a header guard, `#pragma once`, or a file comment. `clang-format` is optional developer tooling and is not a project dependency.

## Build and test

See the [README](README.md#build-and-run-on-windows) for the GCC and MSVC presets and CTest commands.
