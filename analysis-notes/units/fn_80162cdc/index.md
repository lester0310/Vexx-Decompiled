---
unit: game/fn_80162cdc
symbol: fn_80162CDC
status: matched
score: 153/153
updated: 2026-12-23
levers: [shared-variable-across-switch-cases]
---

# fn_80162cdc

## Summary

PS2 name `CCommandLinkEvent::Apply`. Sends a creature or the player to a linked actor or a fixed
position. Exact by `verify_unit.py`; the full DOL gate is still pending.

## Attempts

- 2026-12-21: 150/153 in a scratch build, saved in [`2026-12-21-draft.md`](2026-12-21-draft.md).
  The type test needs `const TypeInfo* wanted = Type;` declared after the `GetType()` call to get
  `cmpw r9,r3`. In case 0 the player cast result went through `r6` in retail (`mr r6,r31`,
  `li r6,0`, `mr. r3,r6`) but straight into `r3` in ours. About 80 cast and call forms gave the
  same result.
- 2026-12-23: installed the draft in `src/` (150/153), then declared one `CPlayerObject* player`
  before the `switch` and assigned it in both cases. `verify_unit.py` → `OK fn_80162CDC 153/153`.
  `asmcheck.py` → 0 asm instructions. `lint_fakes.py` → no blocking finding for this unit (5 review
  findings, all `pad` names). `.text` is 0x264 bytes in both objects and neither has `.rodata`.
  The DOL gate was not run here.

## New levers

**Symptom.** Two switch cases (or branches) have the same "cast or null, then test" code. In the
earlier one retail keeps the result in another register and ends with `mr. r3,rX`; ours builds it
in `r3` and tests with `cmpwi r3,0`. The later one already matches.

**Mechanism** (read in the `-ds` and `-dg` dumps). With one variable per case, the variable dies inside its
own block, so cse replaces it with the temporary of the `?:` and the copy disappears. With one
variable shared by both cases, its last use is after the block of the first case, so cse keeps it
as the canonical register and the copy `player = temporary` stays. combine then joins the copy
and the null test into `mr.`. The temporary is no longer copied to `r3` itself and gets `r6`,
the register in which the parameter `target` arrives. In the last case nothing uses the variable
later, so the code there does not change. It is the playbook's section 2.1 (shared function-scope
`tmp`) applied to a named variable.

**Template.**

```cpp
CPlayerObject* player; // before the switch, not in each case
switch (kind) {
case 0: player = Cast<CPlayerObject>(target); if (player) First(player, source); break;
case 1: player = Cast<CPlayerObject>(target); if (player) Second(player, position); break;
}
```

**Measured.** 150/153 before, 153/153 after, no other change in the code.

## Blockers

- None.
