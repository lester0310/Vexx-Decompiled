# `bosses_cnormalyabu2` match

- Date: 2026-11-11
- Unit: `game/bosses_cnormalyabu2.cpp` (`0x801BC134`, `0x2A8` bytes)
- Function: `Bosses::CNormalYabu2::Begin`

## Behaviour

Calls `fn_801B5D88`, then walks the level's `0xAC` container once. The
container's `+0x8` count guards a safe pointer-style begin; each node's `0x74`
name is compared with thirteen string literals. The `0x624` target receives the
`CDefault`-style actor, while a six-entry `{first, second}` config array at
`0x614` receives the other twelve in retail order:
`0x00, 0x08, 0x10, 0x18, 0x20, 0x28` for the `first` fields and
`0x04, 0x0C, 0x14, 0x1C, 0x24, 0x2C` for the `second` fields. The loop advances
with `fn_802256C0`.

The match requires the source-level `SafePtr` object because the loop test
reloads the stack copy; writing the condition directly from the local pointer
changes the register allocation.

## Symbol naming

The retail symbol is the literal `Bosses::CNormalYabu2::Begin`, while GCC 2.95
mangles the source definition as `Begin__Q26Bosses12CNormalYabu2`. The vtable
data object `auto_04_802A678C_data.o` references the literal name, so the
source object could not link while the symbol table retained the literal form.
`config/GJXP51/symbols.txt` now uses the mangled name; the retail object split
and vtable relocation are regenerated consistently, and the linked DOL is
unchanged.

## Verification

- `170/170` instructions, `680/680` bytes.
- Relocation-aware comparison: 100%; every local branch target and external
  relocation symbol matches retail.
- ObjDiff: `100.0%` / `complete: true`.
- `asmcheck`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`.
