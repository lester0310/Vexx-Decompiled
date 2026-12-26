# view (planned join)

- **Units:** `view_core`, `view_convert_point`, `view_math_suite`, `view_orientation_matrices`, `view_planes_and_rays`, `view_screen_ray_and_edges`, `view_box_tests`, `view_bbox_in_view`,
  `view_horizontal_look`, `view_cleanup`, `view`, `view_accessors`: 0x8000E384-0x80011A48, all with `-mps-float`, one block of x_debug strings (0x80258938). `.rodata` would be 0x80258938-0x80258B48.
- **Status:** Matching as 12 units. Read on 2026-12-26 for the join, nothing changed yet.

## Plan for the join

- All functions belong to the class `view` in `view.hpp`. The order in the PS2 build is the same (0x00332D10-0x00337060).
- **The work is in the constants.** Most units read them by label (`lbl_802589A4` and so on). In one file they must be literals, or named constants at their place. Change one function at a time and compare.
- Constants that nothing here reads (for example 0x80258AD0-0x80258AE8 and 0x80258B04-0x80258B2C) belong to functions that the linker removed. `PolyInView`, `SphereVisCheck` and
  `GetSphereVisConstants` are in the PS2 build and not in ours.
- `GetFrustum` is written five times under other names. It is one method in the PS2 build: try one inline method.
- Many matrix helpers write fields through byte offsets (`(char*)&t+4`). Try `t.M[0][1]` first; the shared rotations of `Emit.cpp` have that form.
- 0x80258A38 is a table of 24 numbers (the corners of the six sides of a box): a `static const int` array in `OrientedBBoxInView`.
