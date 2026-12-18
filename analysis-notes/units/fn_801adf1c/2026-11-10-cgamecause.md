# `fn_801ADF1C` and `CGameCause::CreateCause` matches

- Date: 2026-11-10
- Units: `fn_801adf1c`, `cgamecause_createcause`

## `fn_801ADF1C`

The retail predicate takes two arguments (`safe_ptr` slot and candidate
actor), but the source declared it as a one-argument call. Restoring the
second argument reproduces the retail call setup exactly:

```cpp
int fn_801ADF1C(char* self, char* arg) {
    int ret = 0;
    char* target = self + 0x2F8;
    if (fn_802547E0(target, arg) == 0 && arg[0x30] == 0) {
        fn_80254298(target, arg);
        ret = 1;
    }
    return ret;
}
```

- `24/24` instructions, `96/96` `.text` bytes, all differing bytes inside
  relocation fields.
- ObjDiff: `100.0%`, `complete: true`.

## `cgamecause_createcause`

The unit was already byte-identical; only the `symbols.txt` definition entry
used the demangled spelling `CGameCause::CreateCause`, which the assembler
cannot emit. Renamed to the compiler spelling at the same address:

```
CreateCause__10CGameCausePCc = .text:0x8015F358;
```

- `71/71` instructions, `284/284` `.text` bytes, `outside_relocs=0`.
- The five apparent branch mismatches are the known `.L_00000100` label
  normalization artifact; no bytes outside relocations differ.
- ObjDiff: `100.0%`, `complete: true`.

## Verification

- `ninja build/GJXP51/main.dol`, then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
  (retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- `asmcheck`: 0 asm instructions in both sources.
