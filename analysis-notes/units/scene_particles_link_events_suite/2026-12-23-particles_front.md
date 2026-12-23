# particles_front: 0x80052C50 to 0x8005BD80

The range is now nine sources, one per presumed original file. File names and limits follow the PS2 names and the static initializers; they are inferred.
The suite source and `splits.txt` are unchanged, and nothing is promoted. Not run: `verify_unit.py` on the new files (they are not configured), the DOL gate, `asmcheck.py`.

Measured with `rangecheck.py scene_particles_link_events_suite src/game/<source>.cpp -mps-float`. "Stub" is an empty body that is not written yet.

| Source | Range | Exact | Const | Total | Not exact |
|---|---|---|---|---|---|
| `level_fragments` | 0x80052C50-0x80052FE8 | 7 | 0 | 9 | 2 stubs |
| `particle_container` | 0x80052FE8-0x80053C28 | 6 | 0 | 9 | 3 stubs |
| `pre_cache_manager` | 0x80053C28-0x80056184 | 5 | 0 | 22 | 17 stubs |
| `link` | 0x80056184-0x80057438 | 5 | 0 | 13 | `__pp__18CLinkCauseIteratorFv` size 156/160; `fn_80057360` size 84/92; 6 stubs |
| `link_cause` | 0x80057438-0x800578E8 | 7 | 0 | 11 | `fn_80057594` 8/24; 3 stubs |
| `link_conditional` | 0x800578E8-0x80058134 | 7 | 0 | 13 | `fn_80057C00` size 8/568; `fn_80057E68` 5/21; 4 stubs |
| `link_event` | 0x80058134-0x8005A3BC | 22 | 0 | 36 | `fn_80059CCC` 6/34; 13 stubs |
| `post_effect_link_events` | 0x8005A3BC-0x8005B6F0 | 42 | 0 | 43 | `fn_8005A6B4` 88/90 |
| `predefined_link_causes` | 0x8005B6F0-0x8005BD80 | 3 | 0 | 4 | `fn_8005B898` size 708/712 |
| **Total** | | **104** | **0** | **160** | |

Newly exact in this session (10): `fn_8005A3BC`, `fn_8005A4A0`, `fn_8005A584`, `fn_8005AD04`, `fn_8005AEE4`, `fn_8005B020`, `fn_8005B48C`, `fn_8005B6F0`,
`fn_8005BB60`, `fn_8005BC90`. The other exact functions were taken over from the suite source.

## Open near misses

- `fn_8005A6B4` 88/90: the diff shows only the integer-to-float bias, addressed through our `.rodata` (retail `lbl_8025C678`). `rangecheck.py` prints FAIL, not CONST; not investigated.
- `fn_8005B898` 708/712 bytes: retail keeps a second copy of the hour (`mr r8,r4`) and has the two range flags in r31/r3 where we have r3/r31.
  The PS2 form (`everyDay && !everyHour`, and so on) is in the source. Ten more variants of locals, order and helpers also gave the wrong size.

## New levers

- **-mps-float for this range.** Symptom: `fn_8005A6B4` has a frame 16 bytes too small with two saved FPRs. With the flag it went from 72/90 to 88/90, and no function that was exact was lost.
- **Switch that leaves the result alone.** Symptom: an unknown case returns the earlier result in r3 (`beqlr`, `blr` in each case). An inline function that returns the
  comparison gave 428/424 and 308/304 bytes; a macro that assigns to the same `result` variable gave `fn_8005B6F0` and `fn_8005BB60` exact.
- **Three floats or bytes from a returned vector.** Pass them to an inline setter of the object that owns the fields (`effect->SetTint(v.x, v.y, v.z)`). A setter of a
  nested struct adds an `addi` for its address (232/228 bytes); the setter of the owner is exact.
- **Colour word to bytes.** Locals `d = v >> 24; c = (v >> 16) & 0xFF; b = (v >> 8) & 0xFF`, then stores 3, 2, 1, 0 (45/54 with direct stores, then exact).
- `index = node < 0 ? size : node` in one expression with the `- 1` instead of changing `node` first (`fn_8005BC90`, 46/60 to exact).

## Next step

Give `CLinkCause`, `CLinkConditional` and `CLinkEvent` real constructors and virtual destructors. Idea, not compiled yet: derive them from `CGameClassAllocator` (an empty base
would explain the unused word at 0), put the name string at 4 and the instance count in an inline helper, and map the constructor, destructor and table names in `sym_fixups.json`.
That covers `fn_80057594`, `fn_800575F4`, `fn_80057E68`, `fn_80057EBC`, `fn_80059CCC`, `fn_80059D54` and the inlined copies in `fn_80057438` and `fn_800578E8`.
Then the container destructors, the pre-cache loaders and `EnableParticleSystem`.
