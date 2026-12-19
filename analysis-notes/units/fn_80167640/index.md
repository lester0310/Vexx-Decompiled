---
unit: game/fn_80167640
symbol: fn_80167640
status: near-match
score: 122/128
updated: 2026-12-18
levers: [mps-float, placement-new-ctor-wrapper, sched1-death-preference, const-ref-ctor-arg]
---

# fn_80167640

## Summary

Constructor for the 0x3890-byte player-type actor that fn_8019319c allocates. fn_80182988 is
probably `CPlayerObject::Initialize` (PS2 match, high confidence). The source is a real class:
a `Base` (CActor ctor plus the vtable store at +0x260), then member subobjects whose inline
ctors call the `fn_` member ctors. Trivial-ctor arrays (30, 5, 3, 4, 2 elements) produce the
empty `bdnz` / count-down loops. An `extern "C"` wrapper calls `::new (self) CThing(a, b, c)`.
The loop pass hoists the member addresses into r17–r30, as in retail.

## Attempts

- 2026-12-18: rewrote the flat cast-based source (496/512 bytes, mostly mismatched) as a real
  class/ctor with placement new. Size and frame now match with `-mps-float`. Real struct
  members, instead of `*(float*)(self+N)`, fixed the `lfs f2` load ordering in the body. Changing
  the order of the body stores (each value's last use first: m_ef8.m_5c=0, m_a4c.m_18=2,
  m_ef8.m_60=f0, flags|=8 last) reproduces the retail store order (sched1 `INSN_REG_WEIGHT`
  prefers stores that kill a register). Passing the 1.0f (`lbl_80279E30`) into F2856 through a
  `const float&` ctor argument makes its load depend on the previous float store, as in retail.
  `verify_unit.py` → `122/128`; 123/128 once the sym_fixups rename below is applied (checked with
  objcopy on a scratch copy). `asmcheck` 0.

## Blockers

- Needs `extra_cflags=["-mps-float"]` in configure.py: one saved FPR (f31) and 8 unused bytes.
- Needs a `tools/sym_fixups.json` entry `"fn_80167640.o": [["Initialize__10CGeneratorFv",
  "CGenerator::Initialize"]]`, because retail relocates against the demangled-style symbol
  `CGenerator::Initialize`.
- Residual (5 insns at 0xec–0x100): retail emits `li r0,0; lis r9; stw r0,4(r30); lis r11;
  mr r3,r26; lfs f13`, and we emit `lis r9; li r0,0; lfs f13; lis r11; stw r0,4(r30); mr r3,r26`.
  In retail the E2C load waits for the F2840 int store. Making it non-unchanging (a `const float&`
  ctor argument) fixes this window, but it adds an `fmr` copy and shifts every hoisted address
  register (516 bytes). Tried and rejected: statement orders and init-list forms, a float-typed
  zero field, non-const externs, by-value float arguments.
