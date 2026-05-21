# CMake Build Notes

Fill this out per project.

## Configure command

```bash
cmake -S . -B build -G Ninja
```

## Build command

```bash
cmake --build build --config Release
```

## Common audio plugin dependencies

- JUCE
- iPlug2
- VST3 SDK
- AudioUnit SDK / Xcode
- ASIO SDK on Windows if needed
- Ninja or Xcode generator

## Build-log rule

Fix the first real error first. Later errors are often fallout.

## Agent warning

Do not let an agent rewrite the whole build system to fix one missing include.
