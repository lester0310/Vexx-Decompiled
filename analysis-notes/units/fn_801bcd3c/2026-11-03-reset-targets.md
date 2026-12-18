# `fn_801BCD3C` reset-targets wrapper

- Retail range: `0x801BCD3C`–`0x801BCD5C` (`0x20` bytes).
- The routine forwards its receiver to `CGeneralAi::ResetTargets`.
- The C++ reconstruction emits the exact retail object text
  `9421fff8 7c0802a6 9001000c 48000001 8001000c 7c0803a6
  38210008 4e800020` and the same relocation to
  `CGeneralAi::ResetTargets`.
- The unit is promoted to `Matching`.

Verification:

- `ninja -v build/GJXP51/src/game/fn_801bcd3c.o`
- `objdump -s -j .text` on candidate and retail objects
- `objdump -r` on both objects: identical relocation

Handoff:

- Target: `fn_801BCD3C`, exact 32/32-byte text match with matching relocation.
