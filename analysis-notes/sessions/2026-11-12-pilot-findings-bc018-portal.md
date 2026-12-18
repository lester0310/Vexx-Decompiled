# Pilot findings — `fn_801bc018` / `player_portal_enter` — 2026-11-12

Both parallel pilot sessions (`vexx-opus-4`, `vexx-opus-3`) exhausted their
budget before writing `RESULTS.md`. Neither banked a source improvement: the
worktree edits were non-improving loop-form experiments and were not applied.
The investigations did produce two reproducible codegen findings and an
operational worktree-bootstrap note.

## Worktree bootstrap (operational)

A fresh worktree starts with a **121-line skeleton `build.ninja`**; `build.ninja`
is generated and untracked, and `build/GJXP51/` does not exist yet. Running
`configure.py` directly appears to succeed but only rewrites the skeleton,
because `tools/project.py` needs `build/GJXP51/config.json` first.

Correct bootstrap:

```sh
ninja build/GJXP51/config.json   # dtk split -> config.json
# the `configure` rule then regenerates the full ~40k-line build.ninja
ninja build/GJXP51/src/game/<unit>.o
```

Also: each worktree's `build/` is symlinked to the main repo's `build/`, so
`build/tools/wibo` is shared. Parallel worktrees can hit
`OSError: [Errno 26] Text file busy` when ninja tries to re-download wibo while
another worktree is running it. Retrying after the other job finishes works;
do not delete or replace `build/tools/wibo` (the tracked wrapper is `tools/wibo`).

## Empty constant loops — `fn_801bc018` (sibling `fn_801b7c10`)

Retail `fn_801BC018` encodes the six-iteration empty loop as a **self-branch**:

```
li    r0, 6
mtctr r0
bdnz  .        # 42 00 00 00, branch to itself (offset 0)
```

ProDG 3.9.3 emits a **forward** `bdnz` for every empty loop form tested:
`i < 6; i++`, `i = 6; i--`, `k != (unsigned)-1`, etc. all become
`li; mtctr; bdnz <forward>` (offset != 0), i.e. the branch leaves the loop
instead of repeating it. This is the same class already recorded for
`fn_801b7c10` ("bdnz schedules forward").

- Adding a real body (`for (i=0;i<6;i++) buf[i]=0;`) produces a genuine
  backward `bdnz` to the store. ProDG does **not** eliminate the dead
  stack-array stores, so a body is preserved.
- Therefore retail's empty loop is not reproducible from a plain empty C++
  loop with this compiler revision. It is a closed codegen class for Phase 2
  (no inline asm / volatile games allowed).

The session also mapped the constructor:

- `fn_801CF80C` is the `CCreature` base constructor; it sets
  `self+0x260 = lbl_802C1AE0` and `self+0x578 = 1`.
- `fn_801BC018` then overwrites the `+0x260` vtable three more times:
  `lbl_802C06E8`, `lbl_802BF200`, `lbl_802BCBD8` (four-level hierarchy).
- Member constructors: `fn_80254CC8(self+0x5D4, buf)` (list ctor),
  `fn_80254E00(self+0x610, 6, buf+2, buf+4)` (six `pair<safe_ptr,float>`
  elements), `fn_8023F044(self+0x640, ...)`.
- Scalars: `+0x5C8 = 0`, `+0x3AF = 0`, `+0x3B3 = 1`,
  `+0x5D0 = lbl_80282C68`, `+0x5E8 = -1`.
- Residual is still constructor store order / stack-scratch scheduling
  (`r27`/`r28` swap around the loop), not just the loop.

## Forward-vector struct copy — `player_portal_enter` (`fn_80182870`)

Retail frame is `0x40` (64) vs compiled `0x38` (56), same saved set
(`f31`, `r30`, `r31`). The copy shape is:

```
load  src.x, src.z, src.y      (order x, z, y)
store forward.x, forward.y, forward.z
mr    r30, &forward            (base register kept)
stfs  f31, forward.y           (overwrite y with lbl_8027C014)
...
lfs   f0, 4(r30)               (RELOAD y from the local for the dot product)
```

The current source instead **constant-folds** the overwritten `y`
(`fmuls f0,f31,f31`) and reuses `f31`; retail reloads it from memory. That is
a concrete lead, but three cheap source shapes were tested and all still fold:
`float* fy = &forward.y; ... *fy * *fy`, an offset store through
`reinterpret_cast<char*>(&forward) + 4`, and a read-back through the same
`char*` cast. None changed the codegen, so a plain alias is insufficient; the
reload would need an opaque barrier (out of Phase 2 scope).

Matched reference `fn_80195150` (34/34, `Matching`) avoids the local copy
entirely — it reads through the source pointer `r9` and uses the declaration
order `y = v[1]; x = v[0]; ...; z = v[2]`, which reproduces
`lfs f0,4(r9); lfs f1,0(r9); lfs f13,8(r9)`.

Sibling evidence that this is a class, not a one-off:

| unit | frame retail / compiled | status |
| --- | --- | --- |
| `player_portal_enter` (`fn_80182870`) | 64 / 56 | NonMatching |
| `fn_80194424` | 48 / 40 | NonMatching |
| `player_glide_landing` | 48 / 40 | NonMatching |
| `fn_8019508c` | 48 / 48 | NonMatching (word copy confirmed; `r30` caches `&angles` vs retail `&direction`) |
| `fn_80195150` | 16 / 16 | **Matching** (no local copy) |

`fn_8019508c` retail keeps `r30 = &direction` and stores
`direction[1] = lbl`, so it is the closest structural reference for the copy
itself. It also exposes a second copy detail: retail copies the vector with
**word** loads/stores (`lwz`/`stw`), while the current source's member-wise
float assignments compile to `lfs`/`stfs`. The retail copy is therefore a POD
struct assignment (`direction = *source;`), not per-component float writes.

This was tested. A local `struct Vec3 { float x, y, z; };` with
`direction = *reinterpret_cast<const Vec3*>(source);` does reproduce the
retail word copy exactly (`lwz 0/8/4` + `stw 8/4/8`), confirming the lead. It
does not reach a match: the compiler caches `&angles` in `r30`
(`addi r0,r1,0x18; mr r3,r0; mr r30,r0`, then `mr r4,r30`), while retail keeps
`r30 = &direction` and recomputes `addi r3/r4,r1,0x18`. That is the same
callee-saved-pointer choice class as `player_portal_enter`, and it costs the
extra `mr` pair. The unit stays NonMatching (49 vs 49 instructions originally;
POD variant 50).

## Leads for the main tree

1. `player_portal_enter`: the `forward.y` constant-fold was tested with three
   alias/offset source shapes and none forced the retail `lfs 4(r30)` reload.
   Treat the +8 frame as closed until a non-asm shape is found.
2. `fn_8019508c`: the POD struct assignment was tested and does reproduce the
   retail `lwz`/`stw` word copy, but the unit still differs on which local is
   cached in `r30` (`&angles` vs retail `&direction`). Same register-allocation
   class as `player_portal_enter`; not finishable by copy shape alone.
3. `fn_801bc018`: the empty-loop `bdnz` is closed; only pursue the constructor
   store-order half if a non-asm source shape can also move the loop.
