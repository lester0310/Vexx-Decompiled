# Demangled retail symbols: four byte-identical units

- Date: 2026-11-10
- Units: `player_gauntlets`, `cgamehud_dt`, `cgamehud_update`,
  `cvexxfeatureslinkevent_apply`

## Root cause

These four units already compiled to byte-identical code, but ObjDiff could
not pair the functions because `symbols.txt` stores some retail function names
fully demangled while the compiler emits the mangled spelling:

| retail object symbol | compiler symbol |
| --- | --- |
| `CPlayerObject::AttemptToHandleMightyGauntlets` | `AttemptToHandleMightyGauntlets__13CPlayerObject` |
| `CGameHUD::__dt` | `__dt__8CGameHUD` |
| `CGameHUD::Update` | `Update__8CGameHUD` |
| `CHUD::Update` | `Update__4CHUD` |
| `CVexxFeaturesLinkEvent::Apply` | `Apply__C22CVexxFeaturesLinkEventP6CActorN21` |

`ngcas` segfaults on `::` in a symbol name, so the demangled spelling cannot be
produced in a source object. Instead the four *definition* entries in
`config/GJXP51/symbols.txt` were renamed to the compiler spelling at the same
addresses. `dtk dol split` applies the name consistently to the definition and
to every retail reference, so the objects and the link stay consistent while
the DOL bytes are unchanged.

`cgamehud_dt` still calls the list predicate under the squashed spelling; the
existing `PROVIDE` alias from the `fn_8015DD20` work binds it to `0x8024FACC`.

`cvexxfeatureslinkevent_apply` was also updated to call the retail spellings
`Player__11CJinxedGameCFv`, `NarrateLink__5CGameFP6CActorPCce` and
`BattleCamOn__13CPlayerObject` directly, so its relocations match retail.

## Verification

| unit | size | matched | instructions |
| --- | --- | --- | --- |
| `player_gauntlets` | 232 | 232 | 58/58 |
| `cgamehud_dt` | 176 | 176 | 44/44 |
| `cgamehud_update` | 148 | 148 | 37/37 |
| `cvexxfeatureslinkevent_apply` | 176 | 176 | 44/44 |

- ObjDiff: all four units `complete: true`, fuzzy `100.0%`.
- `.text`: identical sizes; every differing byte lies inside a relocation
  field (`outside_relocs=0` for all four).
- `asmcheck`: 0 asm instructions in all four sources.
- A forced re-split (`touch config/GJXP51/symbols.txt`) followed by
  `ninja build/GJXP51/main.dol` and `sha1sum -c config/GJXP51/build.sha1`
  reports `build/GJXP51/main.dol: OK`
  (retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- Dashboard refreshed: 1089 / 1936 configured game units `Matching`.

## Note on symbol spelling

Renaming an entry in `symbols.txt` does not move it; the address and size are
unchanged. This is the definition-side counterpart of the `PROVIDE` aliases
used for references, and is only applied where the stored name is a
demangled form that the assembler cannot emit.
