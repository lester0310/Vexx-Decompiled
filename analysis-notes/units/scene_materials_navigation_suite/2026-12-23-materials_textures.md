# materials_textures: 0x80070C98 - 0x800756FC of scene_materials_navigation_suite

Status: first draft, stopped early by the account's usage limit. No near miss was worked on. Nothing is split or promoted.

| Source | Range | Result of `rangecheck.py ... -mps-float` |
|---|---|---|
| (not written) material.cpp | 0x80070C98 - 0x800711DC | 0 of 8 functions written |
| `src/game/material_manager.cpp` | 0x800711DC - 0x800756FC | TOTAL EXACT=33 CONST=0 FAIL=30 |

Per function, as printed:

```
FAIL  fn_800711DC size 4/648
EXACT fn_80071464 92/92
FAIL  fn_800715D4 84/123
FAIL  fn_800717C0 size 348/352
FAIL  CBaseTexture::Load 186/212
FAIL  fn_80071C70 size 236/244
FAIL  fn_80071D64 size 588/616
FAIL  fn_80071FCC 3/29
EXACT fn_80072040 84/84
FAIL  CBaseTextureStage::Load 111/175
FAIL  fn_8007244C 113/139
FAIL  fn_80072678 70/113
FAIL  fn_8007283C 43/54
FAIL  fn_80072914 size 180/348
EXACT fn_80072A70 70/70
FAIL  fn_800740E4 size 168/224
FAIL  fn_800741C4 36/46
FAIL  fn_8007427C 36/46
FAIL  fn_80074334 36/46
FAIL  fn_800743EC size 404/412
FAIL  fn_80074588 20/27
FAIL  fn_800745F4 17/33
EXACT fn_80074678 46/46
EXACT fn_80074730 28/28
FAIL  fn_800747A0 24/25
EXACT fn_80074804 13/13
EXACT fn_80074838 48/48
EXACT fn_800748F8 42/42
EXACT fn_800749A0 32/32
FAIL  fn_80074A20 31/38
FAIL  fn_80074AB8 6/15
EXACT fn_80074AF4 50/50
EXACT fn_80074BBC 54/54
EXACT fn_80074C94 3/3
FAIL  fn_80074CA0 43/53
EXACT fn_80074D74 21/21
FAIL  CMaterialManager::SetupDefaultMaterial size 164/168
EXACT fn_80074E70 9/9
EXACT fn_80074E94 11/11
FAIL  fn_80074EC0 66/68
EXACT fn_80074FD0 63/63
FAIL  CMaterialManager::DeferredPreRender 4/12
EXACT fn_800750FC 27/27
EXACT fn_80075168 1/1
EXACT fn_8007516C 39/39
FAIL  fn_80075208 size 112/120
EXACT fn_80075280 18/18
FAIL  fn_800752C8 size 56/116
EXACT fn_8007533C 41/41
FAIL  fn_800753E0 size 76/72
FAIL  fn_80075428 size 184/248
EXACT CMaterialManager::DeleteMaterial 37/37
EXACT fn_800755B4 57/57
EXACT fn_80075698 10/10
EXACT fn_800756C0 2/2
EXACT fn_800756C8 1/1
EXACT fn_800756CC 2/2
EXACT fn_800756D4 2/2
EXACT fn_800756DC 2/2
EXACT fn_800756E4 1/1
EXACT fn_800756E8 1/1
EXACT fn_800756EC 3/3
EXACT fn_800756F8 1/1
```

## Findings

- The PS2 order and the tables of virtual functions suggest two original files: CMaterial and CMaterials (table 0x802A9C50), then textures, render stages,
  materials and the manager (tables 0x802A9C80 - 0x802A9DC0). Constants of the second file start at or before 0x80260B10.
- `src/game/materials_textures_types.hpp` holds the recovered layouts and the order of the virtual functions. Names are the PS2 names; many field names are guesses.
- `tools/sym_fixups.json` has an entry for `material_manager.o` that maps the C++ names to the retail symbols.

## Open

- Not written: all of material.cpp, and 0x80072B88, 0x80072F58, 0x800736D4 (LoadImageFile), 0x80073B48, 0x80073C78, 0x80073E90, 0x80073FB4.
- Incomplete bodies: 0x800711DC (CUVModifier::Update) and 0x80072914 (the manager's constructor).
- Extra functions: our object also emits the inline helpers of the classes with virtual functions (`BitmapPointer`, `KillTexture` and others). They are not in
  retail and block a split. Untested idea: make them free `static inline` functions.
- Next step: diff each `FAIL` row above against retail, then write the missing functions.

## New levers

- `Internal compiler error 42` in `CBaseTexture::Load(const char*, int)`: gone after the `__asm__("...")` labels were removed from six destructor declarations
  (which one caused it was not isolated). Rename destructors through `tools/sym_fixups.json` instead. Labels on constructors and methods compile.
