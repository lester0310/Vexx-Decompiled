# Matching Wave 6 summary — 2026-11-11

Five token-limited agents worked 30 fresh leaf units in isolated worktrees.
Base commit `6423b75` (brief).

## Result

| Metric | Wave 6 start | Wave 6 end |
| --- | ---: | ---: |
| Complete units | 1,158 | **1,167** |
| Matched functions | 1,725 | **1,734** |
| Matched code bytes | 138,752 | **139,740** |
| Matched code | 5.69% | **5.73%** |
| Byte-complete code | 103,200 | **104,188** |

Nine units and nine functions recovered. The retail DOL SHA-1 verifies.

| Batch | Matched | Units |
| --- | ---: | --- |
| W6-A | 2 | `fn_801a7740`, `fn_801b3b6c` |
| W6-B | 2 | `fn_801a8158`, `fn_801a8d04` |
| W6-C | 1 | `fn_801b4138` |
| W6-D | 2 | `fn_801a494c`, `fn_801b55cc` |
| W6-E | 2 | `fn_80167468`, `fn_80198e40` |

No symbol renames were required this wave; every matched unit linked with its
retail spelling.

## Blocked distribution (21 units)

| Class | Count | Units |
| --- | ---: | --- |
| Frame size (identical body, +8/+16 frame) | 8 | `fn_801673d4`, `fn_801a530c`, `fn_801a91d0`, `fn_801a9328`, `fn_801a4300`, `fn_801a97e0`, `fn_801a9394`, `fn_801a9850` |
| Store order / block placement | 7 | `fn_8019938c`, `fn_801ac468`, `fn_80195a54`, `fn_801ab274`, `fn_801ac20c`, `fn_80198adc`, `fn_801b01d0` |
| Register matrix / condition code | 3 | `fn_801b0ab8`, `fn_801b0b20`, `fn_801995ac` |
| Member-copy addressing | 1 | `fn_80194668` |
| Toolchain — ProDG exits silently on asm labels containing `<` | 1 | `fn_80197574` |
| Loop-body placement (second attempt) | 1 | `player_action_value` |

## Frame-size cluster is now the dominant blocker

Eight of thirty units this wave have a textually identical body and differ only
in stack frame (target +8 or +16 bytes, same saved registers). Combined with
Wave 5 (`fn_801a92c8`, `fn_801ac764`, `fn_801ac7c4`, `fn_801991e4`,
`fn_80189190`), the class is **13 units** — larger than the constant-pool class
was before it was closed, and it is the only remaining cluster big enough to
justify a probe.

Observations worth testing in a single probe unit:

- The delta is always a multiple of 8, and saved-register sets match, so it is
  not a register-pressure difference.
- The extra slot is often addressed via `r1` before the first call, i.e. a
  local whose address is taken or an 8-byte-aligned object.
- Candidate causes: an `LDBL`/`double` temporary (8-byte aligned, forces 8-byte
  frame alignment), a `volatile` local, or a struct returned through a hidden
  buffer.

## Toolchain note

`fn_80197574`: the retail `empty()` call resolves to an ICF-folded literal
template-id (`std::list<...>::empty()`), and writing that label in a ProDG asm
block makes the assembler **exit silently** (no diagnostic, non-zero status).
Any future unit needing an explicit template-id label is blocked the same way.

## Wave 7 recommendation

1. Run the frame-size probe on one unit (`fn_801a530c` is the smallest with an
   identical body) before committing a wave to that class. Either it yields a
   source idiom worth 13 units, or it closes like the constant-pool class.
2. Only 9 units remain in the ≤120 B untouched pool, so Wave 7 needs a wider
   band: extend the leaf pool to `total_code <= 200` with fuzzy < 20%.
3. Keep redundant `mr`, constant-pool, and `player_action_value` excluded.
4. `fn_80197574` is closed by toolchain limitation.
