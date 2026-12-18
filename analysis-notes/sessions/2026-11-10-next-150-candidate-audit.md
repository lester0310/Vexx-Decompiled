# Next 150 candidate audit — 2026-11-10

Audited `archived/tools/next_150_units.txt` against the current ProDG source objects in
`build/GJXP51/src/game/` and the retail-derived object slices in
`build/GJXP51/obj/game/`.

## Verified promotions

The 73 entries in `exact-empty-leaf-units-2026-11-03.json` each have one
four-byte function, the expected `blr` bytes, no relocations, and bytes equal
to the corresponding retail DOL range. They are configured `Matching`.
`verify-empty-leaf-units.py` passes 73/73.

Fourteen units from the next-150 list have identical `.text` and other
non-relocation sections, matching function symbol layout, and identical
relocation records between the source-built and retail object. These were
promoted to `Matching`:

`fn_80198838`, `fn_8019889c`, `fn_801932a4`, `fn_801b51b8`, `fn_801b5304`,
`fn_801b5808`, `fn_80198b50`, `fn_80198bd8`, `fn_8019bce4`, `fn_8019b958`,
`fn_8019bbc8`, `fn_8019bd78`, `fn_8019beb8`, `fn_801a0220`.

## Held candidates

`fn_8019bf50` and `astani_glyph_texture` have identical text bytes and
function layout, but source relocations refer to different symbol names than
the retail object (`__cl__Ct8safe_ptr1Z6CActor` vs
`__cl__17safe_ptr<6CActor>CFv`; `AddSprite__4CHUDPv` vs
`CHUD::AddSprite`). They remain `NonMatching` pending a correct ISO C++98
declaration or verified linker alias.

The other nine full-report candidates have differing source and retail `.text`
bytes or relocation records despite some identical disassembled instruction
words: `fn_8015a668`, `fn_8015dd20`, `fn_8016368c`, `fn_801a2e40`,
`fn_80197f6c`, `fn_8017e854`, `fn_8017a2ec`, `fn_80163548`, and `fn_8017ff0c`.
They remain `NonMatching`.

## Build verification

- `python3 analysis-notes/runs/evidence-data/verify-empty-leaf-units.py`: 73/73.
- `sha1sum -c config/GJXP51/build.sha1`: passed after promotion.
- Refreshed dashboard: 241 / 1,936 configured game units linked.
- `ninja -n build/GJXP51/main.dol`: no work pending.

These results cover the listed candidates only; they do not establish that the
remaining 120 units in the batch have been fully audited.
