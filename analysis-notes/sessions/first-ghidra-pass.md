# First REA/Ghidra pass — Vexx GJXP51

Date: 2026-10-30

## Inputs

- Repository: `AlexWestgarth/Vexx-Decomp`, configured for `GJXP51` (European GameCube release).
- Built target: `build/GJXP51/main.dol`.
- Target SHA-256 observed by REA: `1fca0589d7277f3290616dae3dcca409de4e14bf78936983fbd66a437b2b7b75`.
- Build verification: the repository's `build.sha1` check passed.
- The RVZ remains at the REA project root; `orig/GJXP51/` contains a symlink to it.

## Symbol-seeded analysis

`config/GJXP51/rea-ghidra-seeds.tsv` was generated from the repository's `symbols.txt`: 10,714 unique function entries. REA/Ghidra imports these as caller-supplied symbol assertions before auto-analysis; they are not independent discoveries.

A seeded Ghidra 12.2 analysis succeeded with the explicit `PowerPC:BE:32:Gekko_Broadway` language selected. The seed report for that run recorded 10,712 functions created, 2 already present, and 0 failures or unmapped seeds. This verifies the installed GameCube loader's Gekko language with this Ghidra release for this DOL.

## CDamageInfo constructors

- The repository maps `__ct__11CDamageInfoFfi` to `0x80123678` (32 bytes) and `__ct__11CDamageInfoFfiP6CActorP9CParticle` to `0x80123698` (32 bytes).
- Ghidra's decompiled stores at both addresses match the field layout in `src/game/CDamageInfo.cpp` and `src/game/CDamageInfo.hpp`: damage/value fields are copied into the object, and the trailing pointer/flag fields are initialized as the source describes.
- This is structural agreement, not proof of exact source equivalence. Ghidra inferred generic parameter types; no independent byte-for-byte recompilation was made for these functions.
- The first constructor has nine direct references in the DOL. One caller at `0x80102158` (`fn_80102158`) constructs damage information along a conditional damage path using actor state and an indirect virtual call.

## Limits and next probes

- DOL analysis is static; it does not model runtime initialization or execute the game.
- Keep the repository's `NonMatching` status until the project's matching build confirms a function.
- Next useful probe: resolve `fn_80102158` and nearby actor/vtable fields from the symbol map and surrounding callers, then compare the recovered behavior against an in-game trace or additional source evidence.

## Damage behavior neighborhood

With the symbol seeds and Gekko/Broadway language selected:

- `fn_80102158` at `0x80102158` reads values from two objects, checks a threshold (`DAT_8026c1fc`) and a flag bit on the target actor, constructs `CDamageInfo`, then dispatches through a target-actor vtable slot at `+0x1dc`. The alternative branch dispatches through slot `+0x1d4` with the negated value. The meaning of the threshold and virtual methods is not established yet.
- Adjacent `fn_80102210` at `0x80102210` follows a similar pattern using a value at `param_2 + 0xc`, an optional multiplier at `param_2 + 0x14`, threshold `DAT_8026c200`, and the same actor flag and vtable offsets.
- The named `DoesDamageTo__16CDamageBehaviourCFRC6CActor` at `0x801022dc` returns true only when the behavior's threshold field (`param_1 + 0x1c`) is at or below `DAT_8026c204` and the actor flags at `param_2 + 0x34` intersect the behavior mask at `param_1 + 4`.

These three routines establish a coherent damage-behavior cluster, but the constants, object layouts, and virtual dispatch targets still need names and independent confirmation. Decompiled argument types are inferred by Ghidra.

## Actor health routines and threshold data

The DOL bytes at `0x8026c1fc`, `0x8026c200`, `0x8026c204`, `0x80267c60` and `0x80267c68` decode as IEEE-754 `0.0` in the built image.

- `UpdateHealth__6CActorFR6CActorf` (`0x800d33b4`) subtracts the incoming float from a referenced actor's field at offset `0x18`, returning early when the current value is already at/below zero and clamping the result to zero.
- `UpdateDamager__6CActorFR6CActorf` (`0x800d35e8`) subtracts the incoming float from a field at offset `0x1c` in a related actor/damager object, with a zero floor.
- The negative-value branch in the damage-behavior routines calls an actor virtual slot at vtable offset `0x1d4` with a float and actor reference, which resembles `UpdateHealth`'s declared signature. This is a plausible slot mapping, not yet proven: the vtable data and the indirect target were not resolved.
- The constructed `CDamageInfo` branch calls slot `0x1dc`; its target remains unknown.
