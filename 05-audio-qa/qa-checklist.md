# Audio QA Checklist

## Smoke

- [ ] Plugin/app opens
- [ ] Audio passes through
- [ ] Bypass works
- [ ] Wet/dry mix works
- [ ] Output does not clip at default settings

## Real-time safety

- [ ] No allocations in audio callback
- [ ] No locks in audio callback
- [ ] No logging in audio callback
- [ ] No file/network IO in audio callback
- [ ] No obvious denormal CPU issue on silence

## Audio artifacts

- [ ] No clicks when changing parameters
- [ ] No pop on bypass
- [ ] No zipper noise on automation
- [ ] No runaway feedback
- [ ] No NaN/inf output
- [ ] Silence stays silent when mix/output expect it

## Host behavior

- [ ] State saves/recalls
- [ ] Automation records/plays back
- [ ] Multiple instances work
- [ ] Sample-rate changes work
- [ ] Buffer-size changes work

## Test material

- [ ] Dry vocal
- [ ] Drum loop
- [ ] Bass or low synth
- [ ] Bright synth/pad
- [ ] Guitar or pluck
