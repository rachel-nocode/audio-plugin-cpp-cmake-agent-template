---
name: dsp-review
description: Review DSP code for audio artifacts, real-time safety, and plugin QA risk.
---

# DSP Review

Use before accepting DSP changes.

## Check

- allocations in audio callback
- locks
- logging
- file/network IO
- unsmoothed params
- feedback stability
- denormals
- NaN/inf
- bypass clicks
- sample-rate assumptions

## Verdict

- Pass: safe enough to test in host.
- Fix: specific patch needed.
- Block: unsafe or unverifiable.
