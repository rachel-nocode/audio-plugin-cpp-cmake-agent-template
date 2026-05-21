# Audio Real-Time Safety Rules

- Do not allocate memory in audio callbacks.
- Do not lock mutexes in audio callbacks.
- Do not log from audio callbacks.
- Do not do file or network IO in audio callbacks.
- Smooth audible parameter changes.
- Clamp feedback paths.
- Handle silence without CPU spikes.
- Verify sample-rate and buffer-size assumptions.
