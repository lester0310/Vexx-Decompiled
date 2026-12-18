# fn_801955c8 — `.rodata` ownership for a 12-byte constant block (2026-11-27)

## Result

`game/fn_801955c8` (`fn_801955C8`, 156 B / 39 instructions) is promoted to
`Object(Matching, ...)`.

- `verify_unit.py game/fn_801955c8 --all --allow-section-symbols` → `OK 39/39`
- `ninja build/GJXP51/main.dol && sha1sum -c config/GJXP51/build.sha1` → `OK`
  (`8b48e23a123a4a5509f5ee924bda11bfc780b76e`)
- `asmcheck.py game/fn_801955c8` → 0 asm instructions
- Report: `complete: true`, fuzzy 100.0%, 156/156 code bytes

## Symptom

The plain `0.0f` source matched all 39 instruction words (including retail's
lazy `b 60; fmr f13,f0` else-arm) but emitted a local `.rodata` relocation
instead of retail's undefined `lbl_8027CDA4` at offsets `0x36`/`0x3a`:

```
retail:  lis r9,0 ; lfs f0,0(r9)   -> R_PPC_ADDR16_HA/LO lbl_8027CDA4
ours:    lis r9,0 ; lfs f0,0(r9)   -> R_PPC_ADDR16_HA/LO .rodata
```

Using `lbl_8027CDA4` directly in the source fixed the relocation name but
changed code shape to 152 B: the compiler hoisted `fmr f13,f0` before
`cmpwi r9,0` and dropped the join branch. Literal `0.0f` is required for the
retail branch shape; a named extern load is scheduled differently.

## Fix

1. **Split ownership.** Add the constant's whole symbol range to the unit:

   ```
   game/fn_801955c8.cpp:
       .text       start:0x801955C8 end:0x80195664
       .rodata     start:0x8027CDA4 end:0x8027CDB0
   ```

   `dtk` refuses a partial range: `lbl_8027CDA4` is a 12-byte object
   (`0x8027CDA4..0x8027CDB0`) holding `{0.0f, 0.0f, 1.0f}`.

2. **Emit the full block without changing codegen.** Keep the `0.0f` literals
   in `GetModeTime` and the guard, and declare the remaining two floats as an
   external-linkage array *after* the function:

   ```cpp
   extern const float modeTail[2] = { 0.0f, 1.0f };
   ```

   Unused `static` arrays (including `volatile` and `__attribute__((used))`)
   are eliminated by this compiler; `extern const` forces emission. Source
   order places the compiler's literal pool first (offset 0, referenced by
   the code) and `modeTail` after it (offsets 4 and 8), reproducing the
   retail 12 bytes exactly:

   ```
   00000000 00000000 3f800000
   ```

## Gates / caveat

The strict verifier still reports the relocation-name difference
(`.rodata` vs `lbl_8027CDA4`, 37/39). This is the documented
`.rodata`-ownership class: the linked DOL hash is the authoritative proof that
the section bytes and addresses match. Use `--allow-section-symbols` for the
object gate, as with `fn_801a5484` and `fn_8015d128`.
