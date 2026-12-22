---
unit: game/cspecialcaselinkevent_determinepausemenuhinttext
symbol: CSpecialCaseLinkEvent::DeterminePauseMenuHintText
status: matched
score: 302/302
updated: 2026-12-21
levers: [table read by index, plain char buffers in the loop, wrapper buffer in the inline, -mps-float, own rodata for the double only]
---

# CSpecialCaseLinkEvent::DeterminePauseMenuHintText

## Attempts

- 2026-12-21: rewritten with a real class layout. Levers: reading the hint table as `table[index].member`
  each time instead of through a `const CHeartHint&` gives the `lbzx`/`lhzx` pair; the flag is an
  `unsigned char`, since a `bool` adds a normalisation; the loop uses plain `char[24]` buffers while the
  inlined finger helper keeps the wrapper class. `verify_unit.py` → `302/302`.
- The unit owns only the pooled double (0x802763E8-0x802763F0). Owning the strings and floats too fails:
  the section is padded to 8 bytes, and the next unit's string starts at 0x802763F4.

## Blockers

- None (resolved 2026-12-21).
