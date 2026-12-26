# portal_renderer

## Attempts

- 2026-12-26: on the real `CPortal` and `CPortalManagerHelper` of `portal_types.hpp`, 14/14, own method tables (0x802D1830, 0x802D1B90). `CreatePortalActor` is written out: an inline constructor leaves a copy (15 functions, retail has 14).
  Slot 105 is `RigForCrossPortalActors` and 106 `UnRigForCrossPortalActors`: the helper calls them before and after it draws the actors that cross. Both names were one slot off.
