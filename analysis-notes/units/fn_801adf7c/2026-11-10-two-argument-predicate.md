# `fn_801ADF7C` two-argument predicate guard

- Target: `0x801ADF7C`–`0x801ADFD0`, `0x54` bytes
- Source: `src/game/fn_801adf7c.cpp`
- Retail summary: save `arg` (`r4`), form `self + 0x2F8`, test a predicate,
  then call a second routine with the same two values and return `1`, else `0`.
- Recovered behavior:

  ```cpp
  int fn_801ADF7C(char* self, char* arg) {
      int ret = 0;
      char* target = self + 0x2F8;
      if (fn_802547E0(target, arg) != 0) {
          fn_8025442C(target, arg);
          ret = 1;
      }
      return ret;
  }
  ```

## Key finding

The first call takes **two** arguments. Retail never moves a second value into
`r4` before `bl fn_802547E0`, because `arg` already occupies `r4` on entry.
Declaring the predicate as `fn_802547E0(void*, void*)` and passing `arg`
reproduces the retail schedule exactly:

- `mr r30,r4` (callee-saved copy of `arg`) is emitted in the prologue, before
  `addi r31,r3,0x2F8`, because `arg` is live at the first call.
- `li r29,0` is scheduled after `bl fn_802547E0`.

The previous reconstruction used a one-argument predicate and kept `arg` only
for the second call, which produced two independent-instruction transpositions
(`mr r30,r4` / `addi r31`, and `li r29,0` / `bl`). No register pins were needed;
the final source contains plain C++98 and no inline assembly.

## Verification

- Instruction stream: 21/21 instructions identical to retail (dtk disassembly).
- `.text`: 84/84 bytes; the only differing byte is the `R_PPC_REL14` addend
  placeholder at `0x2B`, which the linker resolves to the same `beq` target.
- Relocations: identical external records `R_PPC_REL24 fn_802547E0 @ 0x1C` and
  `R_PPC_REL24 fn_8025442C @ 0x34`.
- ObjDiff: 84/84 code bytes, fuzzy `100.0%`, unit `complete: true`.
- `python3 tools/asmcheck.py game/fn_801adf7c`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` and `sha1sum -c config/GJXP51/build.sha1`: `OK`.
- Dashboard refreshed: 1076 / 1936 configured game units `Matching`.

The unit is promoted from `NonMatching` to `Matching` in `configure.py`.

## Follow-up

The sibling `fn_801ADF1C` (`0x801ADF1C`, 0x60 bytes) shows the same prologue
shape (`mr r31,r4` before `addi r30,r3,0x2F8`) and calls the same predicate; it
is the next queued candidate and should be retried with the two-argument
declaration.
