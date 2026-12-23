# Span 5: actor physics suite, state of the unsplit sources (2026-12-22)

These sources are written but not in `splits.txt` or `configure.py`: units must leave the front of
`collision_channels_actor_physics_suite` (now 0x800FFA00) in order, and CAutoSpin (0x800FFA00-0x80100604) is not written yet.
Scores are per-function comparisons with the retail suite object, not `verify_unit.py` results.

| Source | Range | Exact functions |
|---|---|---|
| behaviour | 80100604-801006BC | 7/7 |
| behaviours | 801006BC-801008C4 | 5/5 |
| bounce_behaviour (-mps-float) | 801008C4-8010163C | 6/6 |
| channel_change_behaviour | 8010163C-80101EA0 | 6/8 |
| counters | 80101EA0-80102078 | 4/4 |
| damage_behaviour | 80102078-80102330 | 7/7 |
| ground_stepper | 80102330-801023BC | 2/2 |
| interest | 801023BC-80102474 | 4/4 |
| inventory | 80102474-80102664 | 5/5 |

Before the split: make the vtables of behaviour (lbl_802AF5F8) and inventory (lbl_802AF690) external.

## Open in channel_change_behaviour

- `fn_8010163C` (constructor): 12 diff lines, order of the CChangeInfo member stores only.
- `fn_80101750` (Update): the best Bounce helper takes (time, duration, strength), computes the swing first, then the fall time
  (104 diff lines). Its constant pool then has 5.0 before 0.1; retail has 0.1 first. Retail also has 48 more unused stack bytes.

## Levers

- A flags class that starts at 0 and gets a bit set (`CKinds() : m_bits(0)`, `Set(8)`) keeps the zero register alive, which puts
  `mr r3,this` before a zero store in a constructor (`fn_801008C4`). A plain `= 8` cannot.
- A structure of vectors without constructors (`Triple`) stays free of the array-constructor loop and early address setup (bounce `Apply`).
- An unused iterator with a copy constructor adds 8 unused stack bytes (`fn_801007F4`). It is a guess.
