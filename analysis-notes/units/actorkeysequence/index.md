---
unit: game/actor_key_sequence
symbol: fn_800FE3F4
status: matched
score: 9/9
updated: 2026-12-22
---

# actor_key_sequence

## Summary

CActorKeySequence (0x800FE3F4-0x800FEAEC): compares the names of the pressed keys with a sequence. Split from
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-22: matched, 9/9 (DOL SHA-1 OK). In `fn_800FE3F4` the comparison is an inline function; its stack slots are in the order
  of the declarations (word, position, wanted word, wanted position), and `Word::Read` itself returns whether it found a word.

The source file was `actor_key_sequence.cpp` until 2026-12-26; it is `ActorKeySequence.cpp` now.
