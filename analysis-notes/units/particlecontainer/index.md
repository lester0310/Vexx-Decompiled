---
unit: game/particle_container
symbol: particle_container
status: matched
score: 9/9
updated: 2026-12-26
levers: []
---

# particle_container

## Summary

Particle systems of a level.

## Attempts

- 2026-12-24: 6/9 to 8/9 with real classes.
- 2026-12-24 (constants): the unit owns `.rodata` 0x8025A768-0x8025A8A8 in `splits.txt`; every word equals retail and `verify_unit.py` gives 8/9. Strings are literals now.
  `EnableParticleSystem` needs its two factors as `const float` before the conversion. Retail has "data\\particle\\" twice: `x_strlen` takes a named array, `find` a literal.
  With two literals `SpawnParticle` gets 38 different instructions. Only `SpawnParticle` (`r22`/`r23`) blocks it.
- 2026-12-24 (PS2-first pass): `SpawnParticle` still 4 of 245. PS2 shows `start = find + strlen - 1` and `data + (start + 1)`; 11 forms gave 4 to 68. `flags` and `matrix` have equal priority (2 uses, 147 instructions). PS2 gives no
  other hint. Next idea: something that makes the life of `flags` one instruction shorter.
- 2026-12-26: the file owns more of its data: .rodata 0x8025A6F8-0x8025A8A8 (was 0x8025A768-0x8025A8A8). `verify_unit.py` -> 8/9 functions (`SpawnParticle` 241/245, open before this change too). The section is equal to retail, but the unit is still `NonMatching`, so the game links the retail copy.

## Blockers (solved on 2026-12-26, see the last attempt)

- `SpawnParticle`: 4 of 245 instructions differ, only `r22` and `r23` (flags and matrix) are swapped. The register priorities are equal. About 20 forms were tried. Best idea: "Find the missing instruction" in the playbook.
- 2026-12-24 (match/leftovers): 8 of 9 exact, `SpawnParticle` 4 of 245 differ: `flags` and `matrix` have each other's register (r22, r23). Cause (`-dl`): both have 2 uses and live 146 and 147 instructions, which is the
  same priority, so the first parameter wins. Retail gives `matrix` the first register, so it has one more use there (one that leaves no instruction), or a clearly shorter life. About 28 forms without effect: named locals for the
  arguments, other parameter types of `Spawn`, wrappers for `Spawn`, `return` of the call, `Shimmer()`, a reference to `matrix`.
- 2026-12-24 (Fable pass): still 8 of 9, `SpawnParticle` 4 of 245 (`r22`/`r23`). About 25 forms measured, none kept. Findings from the compiler source (`GC source code/NGC_GNU_SRC/NGC/gcc`):
  - `recompute_reg_usage` counts the references again just before `local_alloc`, and haifa `sched1` sets the live lengths. `flags` 2 uses/146, `matrix` 2/147, `vars` 2/147 give 136, 136, 136.
    Retail's order `matrix`, `flags`, `vars` needs `matrix` between 137 and 436, which is 3 references (204) or a life of 145 or less. `name` (4/183) and `&file` (6/274) are also tied at 437:
    one more instruction in both lives swaps `r24`/`r25`, one or two fewer keep the tie.
  - The life cannot change: both blocks are fixed (parameter copies in order; at the call sched1 gives `r3 r5 r6 f1 r7 r10`, weight and luid order). So `matrix` had a third reference that leaves no instruction.
  - No effect (4 differ): `const matrix4& m = matrix` or a pointer, at the top, after `particle = 0` or inside the `if`; the same for `flags` and `vars`; all three. gcse copy propagation removes them.
    The whole body as an inline function with 6 parameter orders: 45 (other return code, same registers).
  - Proof of the cause, guesses and NOT in the source: a block that is never entered and names `matrix`. `if (static_cast<unsigned char>(flags) >> 8) return (CParticle*)&matrix;` as the first statement
    of the `if` body gives retail's `r22`/`r23` with 245 instructions, but swaps `r24`/`r25` (9 differ). At the end of the function with `particle` in the test: 6 to 10 differ (argument order at `Spawn`).
    No measured form is exact.
  - Next idea: find what the original had there: a use of `matrix` that combine deletes (for example a debug check of the matrix that is always false), placed where `name` is not live or is not lengthened.
- 2026-12-24 (Fable pass 2): still 8 of 9, `SpawnParticle` 4 of 245 (`r22`/`r23`). 10 more forms measured, none kept, source not changed.
  - PS2 (0x293270): `matrix` is copied to `s6` at the top and passed to `Spawn` as it is. No matrix operation, no test, no second use. So there is no expression to put in an inline function with a reference parameter.
  - The `-dl` dump again: `flags` (84) 2 uses/146, `matrix` (85) 2/147, `vars` (86) 2/147. In the last block sched1 gives `r3 r5 r6 f1 r7 r10 r4 r8 r9`; `matrix` dies 2 insns after `flags`.
    Retail needs `matrix` at 145 or less, or a third reference that is still there at `local_alloc`.
  - No effect (4): `Ref(matrix)` (inline, returns its reference parameter), `*&matrix`, `level->deltaTime` as a local `float`, through an inline accessor with a reference parameter or through a local `CLevel*`, typed constants for the two zero arguments.
  - Worse: `Spawn` through an inline function with all arguments, by value or by reference: 40 (`r24` to `r29` move, `r22`/`r23` stay swapped). Two `Spawn` calls, one in the shimmer block and one in an `else`: 33 (251 instructions; the two calls are joined only in part).
  - Fact for later: retail joins the two error paths (`b` from the `LoadPartDef` failure into the warning and the three `Delete` calls of the other), so the cross-jump after reload runs here. A use of `matrix` that only it removes
    (a second identical `Spawn` call) would count as a third reference at allocation, but then `flags` and `vars` get one too, and no natural second call was found.
  - Left: the third reference of pass 1 is still the only measured way (never-entered block, a guess, 6 to 10 differ). Nothing in PS2 or in retail says what it was.
- 2026-12-26 (work/open2): **`SpawnParticle` 245/245, 9/9, `Matching`.** `flags` and `vars` are passed on through references (`const int& spawnFlags = flags;`). Taking the address of a parameter gives it a new pseudo register with a higher
  number (`gen_mem_addressof` in `function.c`); the priorities stay equal (136), so `matrix` now has the lowest number and gets `r23`. Measured: only `flags` 4, only `vars` 4, both 0; `*&flags` with `*&vars` 0; a pointer to each 0;
  an inline function that returns its reference parameter 0; `Spawn` through an inline wrapper with reference parameters 40. That both addresses were taken is certain from the numbers, how is a guess (INFERRED).

The source file was `particle_container.cpp` until 2026-12-26; it is `ParticleContainer.cpp` now.
