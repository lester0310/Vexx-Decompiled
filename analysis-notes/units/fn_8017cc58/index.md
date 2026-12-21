---
unit: game/fn_8017cc58
symbol: fn_8017CC58
status: matched
score: 298/298
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, or-chain-early-return]
---

# fn_8017CC58

## Attempts

- 2026-12-21: matched 298/298. PS2 name (high): `CPlayerObject::ShouldGrabWall`.
  - Logic fixes: `velocity.y` and `normal.y` are zeroed after the copies; the
    `+2124` test is on `self`, not `other`; a centred stick and
    `m_Counter <= 9` refuse the grab; the last call takes `&normal`.
  - The whole refusal test is one `||` chain in `if (...) return 0;`. Storing it
    in a flag first adds a saved register and four instructions.
  - `if (!call()) return 0; return 1;` gives the retail tail; the inverted form is
    two instructions shorter.
  - `-mps-float`, literals, own `.rodata` `0x8027A6E8..0x8027A6F0`.
  - The class layout and "can interact" chain come from the matched sibling `fn_8017d67c`.

## Blockers

- None (resolved 2026-12-21).
