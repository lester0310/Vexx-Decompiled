# Viewport accessor match, GJXP51, 2026-11-02

## Scope and result

`src/game/view_accessors.cpp` now owns `.text` `0x800118B0`–`0x80011A48`
(408 bytes, six functions) and `.rodata` `0x80258B30`–`0x80258B48`
(24 bytes). The added code is 328 bytes:

| Routine | Address | Size | Result |
| --- | --- | ---: | --- |
| `GetYFOV(f32&) const` | `0x80011900`–`0x800119C0` | 192 B | Exact |
| `CalculatePixelSizeForYFOV(f32) const` | `0x800119C0`–`0x80011A34` | 116 B | Exact |
| `GetZLimits(f32&, f32&) const` | `0x80011A34`–`0x80011A48` | 20 B | Exact |

`build/GJXP51/report.json` reports 408/408 code bytes, 24/24 data bytes,
six/six functions, and one complete unit, all at 100%. The linked DOL SHA-1 is
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`, identical to
`orig/GJXP51/sys/main.dol`. `tools/asmcheck.py game/view_accessors` reports
zero inline assembly instructions. These checks establish exact retail
matching for this unit, including relocations and constants; the intermediate
`fdiff.py` opcode scores alone did not establish that.

## Reconstruction details

`GetYFOV` converts viewport width and height to floats, multiplies height by
`m_AspectRatio`, then calculates `2 * x_atan(x_tan(m_XFOV * 0.5f) *
(scaledHeight / width))`. Keeping scaled height as an intermediate makes the
division occur after the `x_tan` call, matching the target's `f30`/`f31`
liveness and 48-instruction schedule. An unused four-float local pads the
ProDG frame from `0x28` to the target's `0x38`; it has no runtime use.

`CalculatePixelSizeForYFOV` computes `fov / m_XFOV`, then multiplies by
`m_ViewR - m_ViewL` and divides by `m_ViewB - m_ViewT`. Expressing this as
sequential compound assignments reproduces the target's integer conversion
and register order. `GetZLimits` loads `m_ZNear` at `0xF0` and `m_ZFar` at
`0xF4` and stores to the two output references, matching all five instructions.

The compiler emits a double integer-conversion bias at `0x80258B30`, the
`0.5f` constant at `0x80258B38`, and another double bias at `0x80258B40`.
`splits.txt` now assigns the 24-byte slice to this unit. The original
`symbols.txt` described `lbl_80258B40` as a 0x50-byte object, which prevented
a split at `0x80258B48`; it is now represented as the observed 8-byte bias
followed by a separate `lbl_80258B48` 0x48-byte remainder. The rebuilt DOL
hash verifies the boundary and bytes.

The old `view_yfov.cpp` and `view_pixel_size.cpp` remain as historical
unlinked reconstruction files. `native/build.py` now compiles the integrated
accessor unit only, preventing duplicate definitions in the host library.

## Verification and limits

- `python3 configure.py` and `ninja build/GJXP51/main.dol`: pass.
- `ninja build/GJXP51/report.json`: 100% for the accessor unit.
- `python3 native/build.py`: 11 host components pass, including `view`.
- `python3 tools/asmcheck.py game/view_accessors`: zero instructions.
- `python3 native/build.py --sanitize`: compilation succeeded, but the test
  runner stopped at `inputq_host` because LeakSanitizer cannot run under this
  environment's ptrace restrictions. The unsanitized suite passed.

The host tests cover ordinary viewport values; they do not replace the retail
object and DOL comparison for edge-case floating-point behavior.
