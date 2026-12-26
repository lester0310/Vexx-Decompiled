# view

- **Source:** `src/game/view.cpp`, with `view.hpp`. INFERRED: the file name, from the class.
- **Range:** 0x8000E384-0x80011A48, 32 functions; `.rodata` 0x80258938-0x80258B48
- **Status:** Matching, 32/32, one file

## Attempts

- 2026-12-26: joined from 12 units (`view_core`, `view_convert_point`, `view_math_suite`, `view_orientation_matrices`, `view_planes_and_rays`, `view_screen_ray_and_edges`, `view_box_tests`,
  `view_bbox_in_view`, `view_horizontal_look`, `view_cleanup`, `view`, `view_accessors`). No exception. Evidence for one file: one class, one block of x_debug strings, and the order of the PS2 build.
  - With literals in place of the labels, 30 of 32 functions were exact at once. All 528 bytes of constants are equal. The unread ones belong to functions that the linker removed.
  - `Pivot` is exact in its natural form: `RotateX` and so on on the matrix, `m_WorldOrient *= M`. Two things matter: `operator*=` returns `*this` from a method of its own (199 to 420 of 420), and the
    rotations hold 1.0 as a literal, not as a parameter `const f32& one`, so that it is loaded after the call of `x_sincos`.
  - One inline `GetFrustum` replaces six copies, `Identity` replaces four. `const` locals for 0.5 and 1.0 inside it are needed.
  - Kept, because the match depends on it: `ViewMathSinCos` (414/420 without), `ViewSetMatrixTranslation` (75/80), `EY.X=EY.Y=EY.Z=0.0f` and not `Zero()` (89/191), and the two pointers in `GetV2WMatrix` (12/85).
  - `SphereOnViewFrustum`, the constructor and the destructor are real methods of the class now.
  - The 24 points of `ViewOrientedPoly` (0x802E79C0) and their flag are a static array of the original. They are still read by label.
