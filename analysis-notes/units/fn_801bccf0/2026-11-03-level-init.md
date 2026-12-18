# `fn_801BCCF0` level/player initialization

- Retail range: `0x801BCCF0`–`0x801BCD3C` (`0x4C` bytes).
- The routine reads the level pointer at `self + 0x58`, calls
  `Player__6CLevelCFi(level, 0)`, passes the result with `self + 0x520` to
  `fn_801D3518`, and finally calls `fn_801DB6B0(self)`.
- A preserved `target` local is required for the ProDG register allocation;
  it produces the retail `r29` lifetime and stack frame.
- The C++ reconstruction emits an exact 76/76-byte object match with
  relocations at the same three helper-call offsets:
  `Player__6CLevelCFi`, `fn_801D3518`, and `fn_801DB6B0`.
- The unit is promoted to `Matching`.

Verification:

- `ninja -v build/GJXP51/src/game/fn_801bccf0.o`
- `objdump -s -j .text` on candidate and retail objects
- `objdump -r` on both objects: identical relocation locations and symbols

Handoff:

- Target: `fn_801BCCF0`, exact 76/76-byte text match with matching relocations.
