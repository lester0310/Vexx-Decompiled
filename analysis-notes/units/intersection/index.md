---
unit: intersection
status: matched
score: 15/15
updated: 2026-12-24
---

# intersection

The namespace `Intersection` (0x800B4184-0x800B680C): moving spheres against points, lines, edges and the faces of a box, plus the boxes around a
moving sphere. Function names follow the PS2 release (`analysis-notes/runs/ps2-gc-function-matches.tsv`); field and parameter names are guesses.
Compiled with `-mps-float`. The unit does not own its constants (0x802672A4 on) yet.

The tests for the faces X and Y return the normal of the face Z, and the first test of face Y passes the same line in both cases. Retail has both;
they look like copy mistakes of the original.

## Attempts

- 2026-12-24: 14/15 from nothing. The levers are in the playbook (search `intersection`).
- 2026-12-24: `fn_800B5188` (MovingPointCollidesWithSphere) open, 67 of 238 instructions differ, all from the block after `contact.time` on and the
  registers of `point` and `center`. Retail computes `point + motion * time` before the stores to `contact.position`, but loads the constant of
  `1.0f / radius` only after them, as if a block ended there. Tried without a match: time in a local variable, source before the position,
  `SetPosition`, the position read back from the contact, `SetAlong`, early returns, one exit.
- 2026-12-24 (2): 15/15. `fn_800B5188` exact with `contact.position = center` after `source`, and `Copy(center - source) / radius` with an `operator/` that computes `1.0f / s` itself. With the
  reciprocal written at the call, its constant load moves before the stores (77 different); without `Copy`, two temporaries swap their stack slots (12 different).
- 2026-12-24 (3): complete. Owns `.rodata` 0x802672A4-0x80267340. Four constants after `fn_800B5188` and one after `fn_800B630C` belong to functions that the linker removed; they are named constants. Image SHA-1 OK.
- 2026-12-26: the file owns more of its data: .rodata 0x8026725C-0x80267388 (was 0x802672A4-0x80267388). `verify_unit.py` -> 15/15 functions, `main.dol` identical.
