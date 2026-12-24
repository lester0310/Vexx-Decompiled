---
unit: game/save_files_front
symbol: save_files_front
status: pending
score: 30/32
updated: 2026-12-24
levers: []
---

# save_files_front

## Summary

`CGameSettings`, `CHostInfo`, `CTreeFileManager`, `CLookAheadBuffer` (0x80044A4C-0x80045EFC). `-mps-float` makes no difference here, so the unit does not use it.

## Attempts

- 2026-12-24: 10 to 30 of 32.

## Blockers

- `fn_80045C68` (Seek, 27 instructions, 12 different): retail keeps `base` in r3 and the new position in r9, adds `base + offset` again at the end, and clears `endOfFile` before it sets `mustSeek`. Ours puts the position in r3.
  Tried: `?:`, `if` chain and `switch` for `base`, `Smaller`, a clamp inline, `base += offset` at the end. Best idea: the position belongs to an inline function that takes `base` and `offset`.
- `fn_80044A4C` (constructor of `CGameSettings`, 54 instructions, 49 different): retail loads most float constants right before their store and uses f0 again; ours loads all of them first.
  Order of the stores: 4, 0, 8-28, 40, 32, 36, 44, 48, 56, 52, 64, 68, 72, 60. Tried: initializer list, body assignments, `FloatRange` with references. Best idea: pairs of values set by an inline function that takes `const float&`, also for 32/36.
