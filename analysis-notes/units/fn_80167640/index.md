---
unit: game/fn_80167640
symbol: fn_80167640
status: matched
score: 128/128
updated: 2026-12-18
levers: [mps-float, placement-new-ctor-wrapper, sched1-death-preference, owned-rodata-literal-pool]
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
- 2026-12-18 (follow-up): sym_fixups entry `Initialize__10CGeneratorFv -> CGenerator::Initialize` added → 123/128. Remaining 5 = F2840 window (`li r0,0`/`stw r0,4(r30)` before the E2C `lfs`). Tried: `c = d = z`, init-list `b(0)` with body stores, full init-list (stays 123), named `float z` local, `d` before `c`, `c = d` copy, `*(float*)&lbl` cast and `const float&` ctor arg (both 520/512), non-const extern (123). No change.
- 2026-12-18 (matched 128/128, promoted): owned `.rodata` literal pool (`0.0f`, `9999999.0f`, `50.0f` at `0x80279E2C..0x80279E38`, 12 bytes exact). Replacing `extern const float lbl_80279E2C/E30/E34` with float literals removed `MEM_SCALAR_P` (`/f`) from the `0.0f` load so `lfs f13` depends on `F2840::b = 0`, fixing all 5 residual insns at `0xec–0x100` (and removing the `F2856(const float&)` workaround). Putting `float y = 50.0f;` before the `m_594/m_59c/m_5a0` stores keeps `lfs f2` before them. `verify_unit.py --all` → `OK fn_80167640 128/128`, `asmcheck.py` → 0 asm, `.rodata` 12/12 bytes exact.

## Blockers

- None (matched 128/128; note `config/GJXP51/splits.txt` `.rodata start:0x80279E2C end:0x80279E38` and `tools/sym_fixups.json` `fn_80167640.o` entry left unstaged per pre-existing dirty-file rules — coordinator can commit them in a follow-up).
