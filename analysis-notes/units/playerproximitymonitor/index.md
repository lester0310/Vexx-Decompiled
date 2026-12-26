---
unit: game/enemies_respawner_tracker_proxy
symbol: enemies_respawner_tracker_proxy
status: matched
score: 2695/2695
updated: 2026-12-20
levers: [mps-float, inline-vec3-helpers, scalar-vector-components]
---

# enemies_respawner_tracker_proxy

## Summary

All 73 functions from 0x801E4414 through 0x801E6E30 (exclusive) match the retail object. The text section covers 10,780 bytes. The source still uses byte offsets for actor and vtable fields. The separate lint_fakes check reports 233 blocking offset-cast and char-view findings and 24 review items. The tracker query output type is inferred from its stack slot.

## Attempts

- 2026-12-20 — Stock ProDG and per-symbol verification matched fn_801E5DF4, 5E14, 5E7C, 5F44, 5F74, 600C and 6074 (172/172 instructions). Separate if and else-if assignments raised both property parsers from 17/26 to 26/26. asmcheck found zero instructions.

- 2026-12-20 — Recovered the remaining bodies and restored retail symbol order. Stock ProDG with paired-single saves matched 73/73 functions and 2695/2695 instructions under verify_unit --all. asmcheck reported zero instructions. The eight-byte difference per saved FPR across the unit identifies the paired-single ABI. The projection and motion functions share an inline normalization helper. Reusing the squared length for its inverse and evaluating scaled components before storing them resolved both register schedules. The list lookup at 0x802557C0 consumes r4, confirming the second argument. The camera checks are conditional on separate flag bits.
- 2026-12-20 — The linker crashed with 2,003 inputs. Extended the existing three-object grouping rule to adjacent retail pairs with the same exclusions for automatic data sections. The linked DOL passed SHA-1 8b48e23a123a4a5509f5ee924bda11bfc780b76e. The refreshed report confirms 10,780/10,780 code bytes and 73/73 functions.
- 2026-12-26: `enemies_respawner_tracker_proxy` was split into its original files: `Generator`, `PlayerLineMonitor`, `PlayerProximityMonitor`, `Tracker`, `WavingProjectile`, `WindShip`, and parts of two more (the constructor of `CCreatureRespawner`, and `DialogBackground`). The string blocks give the borders. A function that calls the static initializer with (1, 65535) is the last one of its file. All functions stay exact.
