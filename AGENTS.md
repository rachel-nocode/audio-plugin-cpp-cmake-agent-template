# Audio Plugin Agent Instructions

You are working inside an audio plugin / audio app project scaffold.

This folder is not the product source code by default. Treat it as project context, prompts, QA, and agent workflow unless the user points you to a real C++ project folder.

## Start here

1. Read `01-project-brief/plugin-brief.md`.
2. Read `02-build-queue/tasks.md`.
3. Check `04-cmake-toolchain/build-notes.md`.
4. Use `05-audio-qa/qa-checklist.md` before marking work done.

## Work style

- Prefer small C++ changes with a build step.
- Read build logs before guessing.
- Preserve existing CMake and framework conventions.
- Keep DSP real-time safe: no allocations, locks, file IO, or logging inside audio callbacks.
- Smooth parameter changes when they affect audio.
- Test silence, bypass, extreme settings, sample-rate changes, and buffer-size changes.

## Good artifacts

- implementation plan
- CMake configure/build command
- build log summary
- DSP review notes
- audio QA checklist
- screenshots for UI work
- release/handoff notes

## Done means

- Code builds or blocker is named.
- Audio-risk checks are done.
- No obvious real-time safety issue remains.
- User can reproduce the next step.
