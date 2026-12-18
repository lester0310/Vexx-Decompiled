---
unit: game/fn_80166250
symbol: fn_80166250
status: blocked
score: 301/315
updated: 2026-12-18
levers: [bool-member-materialize, color-ctor-order, purge-addressof-slots, frame-gap]
---

# fn_80166250

## Summary

`fn_80166250` (1260 B). The PS2 name suggestion (high) is
`CRecentPlayerAttacks::Update(f32, CLevel&)`, and the code fits it.

- Each recent attack's timer counts down by `dt`, and expired entries are erased (`fn_80250488`).
- On first use it builds the bounding box (`fn_80166104`) and lists colliding actors into a
  `CQuickVector<CActor*, 300>` (`fn_8004FE84`, mask 0x401).
- For each active actor in range that can collide with the level player, it
  finds the hit bone (`fn_800D3DC0`).
- It skips actors already in the owner's hit list (`find`, `fn_80250748`), and
  otherwise calls `CPlayerAttack::ApplyPlayerAttack` (`fn_8016527C`).

Exact size, **301/315**. The only difference is the stack frame (see Blockers).

## Attempts

- Before 2026-12-18: a flattened source with hand-expanded flag tests
  (`int f = 1; if (!(x & m)) f = 0;`). Result: 1220/1260 B, 209/315.
- 2026-12-18: rewrote it with a `CActor` struct and inline predicates
  (`IsActive`, `IsGroup`, `HasFilter`, `CanBeHitBy` through the vtable entry at
  `+0x260`/`0xF0`), a `CanCollide(a, b)` result-flag inline, engine
  `vector3` operators and `CQuickVector`. Result: 257/315, 1160 B.
  - `? 1 : 0` and `bool` members on `CActor` fold into direct branches. Retail's
    materialized `li 1; andi.; bne; li 0; cmpwi` needs the test **on a
    sub-object**: `struct CFlags { u32 v; bool Has(u32) const; }` for
    `0x34/0x40/0x44`, plus `static inline bool HasPtr(const void*)`. Result: 1256 B.
  - Assign the `CQuickVector` fields in the function body; an inline
    constructor keeps a `this` pointer. Retail stores 0x24/0x28/0x20 directly.
  - Write `!(a < b)` for the plain `bge` range test.
  - Use the engine `color(r, g, b, a)` constructor, which stores A first.
  - Make the hit-list test an inline `bool Contains(...)` (`find(...) != end()`).
  - Result: **exact size, 301/315**. Installed.
  - `objdump` shows `bne-` against retail's `bne+` on the loop back-edges.
    That is only the unrelocated branch target in our `.o`, not a real diff.

## Blockers

- **Frame: retail has 28 more bytes of locals** (CR save at 1300 vs our
  1272; frame 1376 vs 1352). The 14 differing instructions are all prologue and epilogue.
  - `delta` 0x4E0, `victim` 0x4F0 and the debug colour 0x4F4 match retail. They get
    their slots last (purge_addressof). An extra 24-byte local declared in the
    debug block lands *below* them, so the retail gap is also late or purge-time.
  - Tried without effect on the frame:
    - `const float&` / `CActor* const&` parameters;
    - an empty inline debug draw with reference parameters (also with the colour as a temporary);
    - `Contains(T value)` by value;
    - empty destructors on `CQuickVector`/`vector3`;
    - `delta(...)` direct initialization.
  - `GetPosition()` by value adds 16 bytes but also a copy.
  - `player_swim_idle` (the other `ListCollidingActors` caller) hides the
    same kind of gap with a `volatile char pad[16]`. The cause is likely shared.

## Sources

- Engine colour constructor order (A first, then R, G, B).
- Playbook rows on the bool idiom (lines 90 and 108).
