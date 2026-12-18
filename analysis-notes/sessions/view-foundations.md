# View foundations

These source files reconstruct separate GJXP51 routines from the original
disassembly. They are not registered for the retail link yet; each needs a
function-aligned split and object comparison before promotion.

| Source | Address | Evidence and remaining uncertainty |
| --- | --- | --- |
| `view_matrix_lock.cpp` | `0x800116B4` | Stores the argument at offset `0x04`; the matrix-lock name is supported by the PS2 symbol list. |
| `view_position_set.cpp` | `0x80011724` | Checks offset `0x04`, calls `ConvertPoint` with destination system 0, then ORs `0x3c` into dirty flags. The conversion remains supplied by the original binary. |
| `view_matrix_get.cpp` | `0x80011778` | Copies 64 bytes from offset `0x18`. The method name is supported by the PS2 symbol list. |
| `view_yfov.cpp` | `0x80011900` | Superseded by the exact retail implementation in `view_accessors.cpp`; retained as the earlier reconstruction. |
| `view_pixel_size.cpp` | `0x800119C0` | Superseded by the exact retail implementation in `view_accessors.cpp`; retained as the earlier reconstruction. |

All five files compile with ProDG. A host test checked matrix copying, lock
behavior, position and dirty flags with a conversion stub, and both FOV
calculations. This does not establish byte matching or the behavior of the
original coordinate conversion routine.

`view_convert_point.cpp` now implements the world/camera paths at `0x8000E7FC`,
including in-place conversion. Other system values visible in the original
routine remain unclassified and are not implemented. Matrix construction still
depends on `GetW2VMatrix` and `GetV2WMatrix`; the native view test supplies
controlled matrix stubs. These sources are included in the native archive but
remain outside the retail link.

The viewport accessor span `0x800118B0`–`0x80011A48` is now registered in
`view_accessors.cpp`, with the associated 24-byte constant slice. See
`sessions/view-accessors-match-report.md` for exact match evidence and verification.
