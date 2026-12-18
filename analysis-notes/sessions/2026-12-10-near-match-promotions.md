# Near-match promotions — 2026-12-10

| Unit | Before | Promoted | Commit |
| --- | --- | --- | --- |
| `fn_80173f94` | 118/118, full link crashed | 118/118 | `5fe0368` |
| `fn_801af1e0` | 109/139 committed, 117/139 saved candidate | 139/139 | `34c58c4` |

Both units passed relocation-aware `verify_unit.py --all`, `asmcheck.py` with zero asm instructions, the retail DOL SHA-1, and report and dashboard generation.

## Two constant addresses in `fn_801af1e0`

The saved candidate already had the retail X/Z field declaration order and the squared-length and dot-product operand order. Its first difference was at `0xF8`, where the epsilon load issued ahead of the first forward-vector load. The floating-point comparison and part of the vector subtraction then issued in a different order from retail.

Keep both constant addresses in `const float*` locals before reading either value. Read epsilon through its pointer, then zero through its pointer. The first forward-vector loads now come before the epsilon dereference, and the subtraction and `cror` guard follow the retail schedule. Testing each address separately reproduced the residual difference at `0xF8`.

| Epsilon | Zero | Stock ProDG |
| --- | --- | --- |
| Direct | Direct | 117/139 |
| Through pointer | Direct | 119/139 |
| Direct | Through pointer | 117/139 |
| Through pointer | Through pointer | 139/139 |

## Full link for `fn_80173f94`

The implementation from `29769e6` already passed the object and asm checks. Promoting it split an eight-object run of retail inputs. The existing chunk rule dropped that run from partial linking, and `ngcld.exe` crashed with 2,007 input paths. A four-object minimum linked with 1,909 inputs but changed the DOL bytes. A seven-object minimum reduced the inputs to 1,995 and produced the retail DOL with SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`. The promotion uses the seven-object minimum.
