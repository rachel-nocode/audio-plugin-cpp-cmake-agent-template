# Audio Project Brief

## Project name

DreamSpace

## Build target

- Type: audio plugin + standalone
- Framework: JUCE 7.0.12 (via CMake FetchContent)
- Formats: VST3 / Standalone (macOS first)
- Platforms: macOS

## Sound idea

DreamSpace makes vocals, synths, guitars, and drums feel wider, softer, and more dreamy with only a few simple controls. It blends a lush stereo reverb with a warm, low-pass-filtered delay and features a macro "Vibe" control that dial-in space and width.

## General audience promise

Create a beautiful, wide, retro-dreamy ambient space in seconds by turning the "Vibe" knob, without needing to adjust dozens of complicated parameters.

## Controls

| Control | Job | Range | Default |
| --- | --- | --- | --- |
| Vibe (Macro) | Controls reverb width, delay modulation, and overall space | 0.0 - 100.0% | 50.0% |
| Space (Reverb Size) | Reverb decay/room size | 0.0 - 100.0% | 60.0% |
| Echo Time | Delay time in milliseconds | 50 - 1000 ms | 350 ms |
| Feedback | Delay feedback amount | 0 - 95.0% | 40.0% |
| Warmth | Low-pass warmth filter cutoff frequency | 200 Hz - 20,000 Hz | 5000.0 Hz |
| Mix | Wet/Dry mix balance | 0.0 - 100.0% | 30.0% |
| Trim | Output trim level | -24.0 to +12.0 dB | 0.0 dB |

## DSP requirements

- [x] Works at 44.1kHz, 48kHz, 96kHz
- [x] Smooth parameter changes (using LinearSmoothedValue)
- [x] No clicks on bypass
- [x] No runaway feedback (clamp feedback to 0.95)
- [x] Handles silence without CPU spikes
- [x] Wet/dry mix is predictable

## UI requirements

- Size: 600 x 400 pixels
- Style: Dreamy, dark mode, glowing colors (neon violet/teal), clean typography with a prominent macro dial in the center.
- Must show: Macro dial, sliders for reverb size, echo time, feedback, warmth, mix, and output trim.
- Avoid: Clutter, tiny text, and low contrast.

## Build constraints

- CMake minimum: 3.22
- Dependency strategy: FetchContent (JUCE)
- Preferred generator: Ninja / Xcode
- Local paths or SDKs: None (fetched automatically)

## Definition of done

- [ ] Configure succeeds
- [ ] Build succeeds
- [ ] Plugin or app opens
- [ ] Basic audio passes through
- [ ] Parameters move smoothly
- [ ] State saves and recalls
- [ ] QA checklist completed
