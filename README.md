# Audio Plugin C++/CMake Agent Template

Free starter workspace for building audio plugins and audio apps with AI agents.

This repo includes two things:

- an agent workflow template for C++/CMake audio projects
- a small demo plugin project, `DreamSpace`, built with JUCE + CMake

Open `start-here.html` first.

## What is inside

- `CMakeLists.txt` - demo plugin build entry
- `Source/` - demo plugin source
- `01-project-brief/` - fill-in brief for plugin/app goals, framework, formats, and sound target
- `02-build-queue/` - task board for agent work
- `03-agent-prompts/` - prompts for CMake setup, DSP, UI, debugging, and review
- `04-cmake-toolchain/` - CMake presets, dependency, and build-log notes
- `05-audio-qa/` - audio plugin testing checklists
- `06-ui-and-brand/` - UI/visual direction prompts for plugin projects
- `07-release-handoff/` - packaging and demo checklist
- `.agents/plugins/` - optional skills/rules for compatible agent tools

## Use it

1. Open this folder in your agent tool.
2. Fill out `01-project-brief/plugin-brief.md`.
3. Add one task in `02-build-queue/tasks.md`.
4. Paste a prompt from `03-agent-prompts/`.
5. Use `05-audio-qa/qa-checklist.md` before accepting agent work.

## Build demo plugin

```bash
cmake -S . -B build
cmake --build build
```

The build folder is intentionally ignored.

Credit: Rachel noCode.
