# CMake Build Debug Prompts

## Configure

```text
Configure this C++ audio project with CMake. Prefer an out-of-source build folder.

Before running commands:
- inspect CMakeLists.txt
- identify required dependencies
- choose a safe generator

After running:
- summarize configure result
- if it fails, quote the key error and propose the smallest fix
```

## Build failure

```text
Read the build log like a C++ build engineer.

Find:
- first real compiler/linker error
- likely root cause
- exact file/target involved
- smallest patch

Do not rewrite unrelated CMake or source files.
```

## Dependency audit

```text
Audit this CMake project's dependencies. Tell me which dependencies are fetched, vendored, installed globally, or missing. Recommend the simplest setup for someone downloading this as a template.
```
