# fn_801bac3c promotion — 2026-12-10

`fn_801bac3c` was promoted at **139/139** in `4ca039e`. The saved [117/139 candidate](../../runs/sessions-work/near-match-open/fn_801bac3c/best_117of139.cpp) matched through `0xC4` and from the normalization branch at `0x128` onward. The 22 differences were inside the first normalization block.

## First normalization

The saved candidate loaded epsilon at `0xC8` and started the forward-vector length computation before subtracting X. In retail the reference X load comes first, the X store occurs at `0xDC`, and the Y store occurs at `0xFC` before the floating-point comparison. The forward Y zero store at `0x11C` precedes the final Z subtraction and store at `0x120–0x124`.

Separate the target and reference component reads so their order can be tuned independently of the arithmetic and stores. Use a `const volatile Vec3*` for the three reference reads, volatile access for both sides of the target X update, and volatile stores for the target Y update and the forward Y zero. Take both constant addresses before reading their values, as in [fn_801af1e0](../../sessions/2026-12-10-near-match-promotions.md). Use the direct frame field for forward X and the existing pointer for forward Z.

The resulting schedule loads epsilon at `0xF0` after the fused multiply-add, reads target Z at `0x104` between the comparison and `cror`, and retains the existing call, second normalization, and dot-product blocks. The unit uses the existing named constant relocations.

| Stock probe | Result |
| --- | --- |
| Saved candidate | 117/139 |
| Final candidate with ordinary reference accesses | 106/139 |
| Final candidate with ordinary destination accesses | 106/139 |
| Final candidate with direct epsilon and zero reads | 126/139 |
| Final candidate | **139/139** |

## Gates

Stock ProDG build and strict `verify_unit.py game/fn_801bac3c --all` passed at 139/139. `asmcheck.py game/fn_801bac3c` reported zero asm instructions. The rebuilt DOL matched retail and passed SHA-1 verification. The report and dashboard were regenerated.
