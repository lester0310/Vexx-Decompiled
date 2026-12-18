# `fn_801A7D10` particle rational formula

Retail range: `0x801A7D10`–`0x801A7D84` (`0x74` bytes).

The listing in `build/GJXP51/asm/auto_01_801A7BDC_text.s` loads the global particle pointer and reads its effective-time field at offset `0x108`. If that value is not greater than or equal to `lbl_80280218`, it calls `UpdateEffectiveTime__9CParticleFv` and reloads the field. The rest of the function computes, in order:

```text
numerator = lbl_80280220
ratio = numerator / (effectiveTime * lbl_8028021C + numerator)
result = (numerator - ratio) * lbl_8028021C - lbl_80280224
```

The C++ recovery in `src/game/fn_801a7d10.cpp` follows those operations and preserves the unordered comparison branch with `!(effectiveTime >= threshold)`. The symbol map identifies the four labels as 4-byte `.rodata` floats. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
