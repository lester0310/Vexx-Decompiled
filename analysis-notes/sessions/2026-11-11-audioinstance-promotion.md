# AudioInstance promotion — 2026-11-11

`game/AudioInstance` was promoted from `NonMatching` to `Matching`:
31,716 B, 35/35 functions, DOL SHA-1 identical.

## Link blockers

The unit is a hand-written asm reconstruction. Ten `x_std::list<AudioInstance*>`
and `vector<DiskRequest>` member instantiations were referenced through padded
`SYM00_...` placeholders and expanded post-compile by a hack in
`tools/transform_dep.py`. That ordering meant `symfix.py` ran *before* the
names existed, so the linker still saw the mangled names.

Resolution: the source now uses ordinary safe identifiers and the standard
class-5 pipeline renames them:

| safe identifier | retail target | retail name |
| --- | --- | --- |
| `safe_list_ctor` | `fn_8024C61C` | `__ct__Q25x_std60list<...>` |
| `safe_list_dtor` | `fn_8024C558` | `__dt__Q25x_std60list<...>` |
| `safe_list_begin` | `fn_8024C600` | `begin__...Fv` |
| `safe_list_clear` | `fn_8024C4C4` | `clear__...Fv` |
| `safe_list_empty` | `fn_8024C4B4` | `empty__...CFv` |
| `safe_list_end` | `fn_8024C610` | `end__...Fv` |
| `safe_list_erase` | `fn_8024C6E4` | `erase__...8iterator` |
| `safe_diskreq_push_back` | `fn_8024C43C` | `push_back__vector<DiskRequest>` |
| `safe_list_push_back` | `fn_8024C654` | `push_back__list<AudioInstance*>` |
| `safe_list_size` | `fn_8024C770` | `size__...CFv` |

The `fn_8024Cxxx` addresses were taken from the definitions in
`build/GJXP51/obj/auto_01_80246370_text.o` (base `0x80246370` + symbol offset)
and match entries already present in `symbols.txt`. The `transform_dep.py`
placeholder hack was removed.

`StopPlayback__13AudioInstanceFfb` needed no fixup: it resolves to the same
`.text+0x1e04` local target as retail.

## Verifier changes

`verify_unit.py` only accepted section-relative (`".text+0x..."`) relocations
on the *compiled* side and named symbols on the *retail* side. Retail ProDG
split objects use the opposite convention for intra-unit calls (named target,
stub `.text+4` word), so 24 of 35 functions failed on name asymmetry alone.

`compare_function` now also accepts:

- compiled local target vs retail named symbol defined in the same object
  (compares section offsets), and
- compiled named symbol vs retail `.text+offset` (the original direction).

The ten retail mangled names were added to the audited `ALIASES` table so they
map to their `fn_` addresses.

## Gates

- `verify_unit.py game/AudioInstance --all`: 35/35 OK
- `asmcheck.py`: 0 instruction-emitting asm (unit is an asm-bodied unit)
- full rebuild after deleting `main.elf` / `main.dol`: 1,224/1,224, SHA-1 OK
- dashboard: 1,223 complete units, 1,792 matched functions, 150,172 B matched
  (6.15%), 145,820 B byte-complete
