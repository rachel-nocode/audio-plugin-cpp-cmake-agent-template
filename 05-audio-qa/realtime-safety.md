# Real-Time Safety Notes

Audio callbacks must be boring.

Avoid inside audio processing:

- heap allocation
- mutex locks
- disk reads/writes
- network calls
- logging
- UI work
- unbounded loops
- exceptions

Watch for:

- `std::vector::push_back`
- `new`
- `delete`
- `std::mutex`
- `std::cout`
- file streams
- JSON parsing
- parameter values read without smoothing

Safer patterns:

- allocate buffers in prepare/setup
- use fixed-size buffers
- smooth parameters
- clamp feedback
- guard against NaN/inf
- use lock-free or copy-on-write state handoff when needed
