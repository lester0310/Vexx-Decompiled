# Variables move into their source files (2026-12-26)

About 60 files now define their `.data`, 44 their `.bss`, and two SDK files their `.sdata`, which before came from the retail image.
`main.dol` is identical and 10,699 functions match. `complete_data` in the report went from 311,228 to 383,516 bytes.

## How to give a file its `.data`

- `T x = v;` (also `= 0`) goes to `.data` in source order; without a value it goes to `.bss`; `const` goes to `.rodata`.
- The order of the files in `.data` must agree with their order in `.text`; otherwise dtk reports a cyclic link order.
  This moved four objects to another file: the variables of `AudioDriver` belong to `Layer2`, the fog lock to `engine_states`, the type information of `CActor` to
  `actor_collision_response`, and `g_pStreamingVideoManager` is not in `System`.
- Our `.data` sections align to 4, retail's to 8. Where the data in front ends 4 bytes short of a multiple of 8, everything behind it moves by -4.
  `__attribute__((aligned(8)))` on the first variable of the file gives the retail address. The split must then end after the padding too, or `verify_unit.py` cannot compare the section.
- A new first global changes the name of the static initializer (`_GLOBAL_.I.<first global>`), so its `"ctor"` entry in `tools/sym_fixups.json` changes.
- For a file that is not `Matching`, `main.dol` proves nothing about its data: compare the section with the retail object.

## Common symbols

The compiler makes a static class member without a constructor a common symbol, and the linker puts those behind all `.bss`. Still open for this reason:
`m_pSumo` (Sumo), 0x8031EB48 (Yabu), 0x8031ECF4 (WallClimber), `m_FrameTime` (Layer2), and the group at the end of `.bss` (InputManager, ps2_streaming_video, VexxTextMessage),
which probably has to move together. `ActorRef` needs its real constructor.

## Inferred

- `StaticObject`: 23 files have this object of 8 bytes, whose second word is set to 0. The name, and everything but that word, are guesses.
- Emit, Layer2, PlayerAttack and SimpleAnimations hold one static object as plain memory and cast it, because their static initializer is written by hand.
- BlastBug keeps two constants (0x8031EB94, 0x8031EB98) as `extern const`: without `const`, `AttemptToFormCircuit` has another size.
