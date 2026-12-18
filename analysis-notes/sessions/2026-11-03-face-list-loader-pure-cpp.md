# Face-list loader: remove register pins

Updated `src/game/collision_octree_load_face_lists.cpp` (`fn_8011E6D8`, 516
bytes) to remove fixed-register variables, empty inline-assembly constraints,
and asm symbol aliases. External helpers now use direct C linkage with their
target symbol names. The three volatile `FaceListInit` writes remain explicit
zero assignments, and the index decoding and table writes are unchanged. The
unit remains `NonMatching`.

The prior isolated link matched 115/129 words with the register-pinned source;
that result does not apply to this edit. A fresh ProDG compile and linked byte
comparison are pending because `wibo` is blocked here by `Bad system call`.
