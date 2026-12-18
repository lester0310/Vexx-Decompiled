---
unit: game/fn_8018ca1c
symbol: fn_8018CA1C
status: matched
score: 756/756
updated: 2026-12-18
levers: [mps-float, engine-math-inlines, gcse-hash-table-size, vector3-set, rodata-ownership, sym-fixups]
---

# fn_8018ca1c

## Summary

`fn_8018CA1C` (3024 B, `-mps-float`). This is the twin of `fn_8018B1A8` and uses the
same inlines. It clears the translation of the orientation and inverts it into
`this+0xEB8`. It then builds a roll about the bone's forward axis
(`this+0x3868`) and a tilt about the smoothed normal's horizontal axis
(`-this+0x3864`), both in that local frame. Finally it stores
`base * (tilt * roll)`.

## Attempts

- 2026-11-23: behavioural recovery with scalar products (3128/3024 B), see
  `2026-11-23-behavior.md`.
- 2026-12-18: **matched 756/756** (all gates). Path:
  1. Reused the fn_8018b1a8 source (engine inlines, shared `S` in `Normalize`,
     `d + 0xEB8` output, direct-return transforms) and added `-mps-float`.
     The first build was 3016 B, 642 equal.
  2. Wrote the second axis as `v.Set(-n.Z, 0.0f, n.X)`. Retail stores it
     through `this` and reloads X/Y. Separate `v.X = ...` assignments let CSE
     forward them. Size exact, 643/756.
  3. Moved the `n = *(vector3*)(d + 0x3858)` copy before `tilt.Identity()`:
     733/756.
  4. The remaining 23 words were which hoisted `d+0xEC0..0xEF0` pointer gets
     spilled (retail spills ps[1], we spilled ps[5]). Five pointers tie at
     global-alloc priority 31, so the highest pseudo number is spilled. GCSE
     PRE numbers its reaching registers in expression-hash bucket order. The
     hash is `(13340 + offset) mod S`, with `13340 = PLUS + SImode + (REG<<7) +
     regno 82 + (CONST_INT<<7)` and `S = (insns/2) | 1`. We had 874 insns,
     so S = 437. Retail's order needs S = 439 (876–879 insns).
     `bool inverted = OUT.InvertSRT();` adds the insns (they vanish later)
     and gives 756/756. Measured with `-dG`: "Expression hash table (N
     buckets".
  5. `.rodata start:0x8027C458 end:0x8027C46C` (0.0, 1e-4, 1.0, 1e-7, 1e6),
     plus a sym_fixup for `Refresh__6CActorCFv`.

## Blockers

None.
