# `fn_800D6DC0` exact match

- Source: `src/game/actor_type_info.cpp`
- Retail address and size: `0x800D6DC0`, 36 bytes
- Isolated object: `build/GJXP51/src/game/actor_type_info.o`
- Result: all 36 bytes match after resolving the sole `R_PPC_REL24`
  relocation to `SetUpdateGridPlacement__6CActorFv` at `0x800D0BFC`.
- Reproduce with `python3
  analysis-notes/runs/evidence-data/actor-normal-draw-distance-link-check.py`.

The checker compares the current ProDG object against the retail DOL and fails
if its size, relocation, target symbol, or bytes differ. The function writes
the actor's float field at offset `0x5C`, then calls the grid-placement update.
It is the only function in this object, so its exact comparison supports
registering the unit as `Matching`.

The container currently blocks `wibo` with `Bad system call`; a new full DOL
link could not be run in this session. The checked object was already present
and its timestamp is newer than the source. Do not treat the existing DOL
checksum as a substitute for the function comparison above.
