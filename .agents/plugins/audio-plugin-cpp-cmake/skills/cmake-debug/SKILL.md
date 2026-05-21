---
name: cmake-debug
description: Debug CMake configure/build issues for C++ audio projects.
---

# CMake Debug

Use when configure or build fails.

## Workflow

1. Read `04-cmake-toolchain/build-notes.md`.
2. Inspect CMake entry points.
3. Find the first real error in the log.
4. Explain likely root cause.
5. Patch only the smallest needed files.
6. Re-run configure/build if allowed.

## Avoid

- rewriting the whole build system
- changing dependency strategy without reason
- hiding missing SDK/toolchain errors
