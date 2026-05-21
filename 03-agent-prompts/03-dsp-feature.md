# DSP Feature Prompts

## Add creative effect

```text
Add one small creative audio effect based on the plugin brief.

Rules:
- no heap allocation in audio callback
- no locks in audio callback
- no file IO in audio callback
- smooth parameter changes
- protect feedback paths from runaway gain
- keep the first version simple enough to test

Return DSP notes and audio QA risks.
```

## Reverb + delay concept

```text
Design a simple lush reverb + delay effect for general audiences.

Do not clone any existing product. Use this as inspiration only: fun, immediate, few controls, musically useful.

Return:
- control list
- signal flow
- safe feedback limits
- parameter smoothing plan
- test cases for vocals, synths, drums, and guitar
```

## Real-time safety review

```text
Review the DSP code for real-time safety.

Check for:
- allocations
- locks
- logging
- file IO
- denormals
- unsmoothed parameters
- unstable feedback
- NaN/inf risk
- sample-rate assumptions

Give pass/fix/block.
```
