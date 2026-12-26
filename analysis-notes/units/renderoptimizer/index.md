# RenderOptimizer

- **Source:** `src/game/RenderOptimizer.cpp`. INFERRED: the file name, from the class.
- **Range:** 0x800EBD7C-0x800EC998, 9 functions; `.rodata` 0x80269AB0-0x80269BB8
- **Status:** Matching, 9/9

## Attempts

- 2026-12-25: joined from 2 units (`render_grids`, `render_optimizer`). No exception. The functions are methods of the classes now.
  - One file, not two as the note about the header strings said first: the block at 0x80269BB8 belongs to `screen_flash`, which reads the constants right behind it. The three functions of
    `render_optimizer` read no constants, so they gave no evidence. The strings moved to `screen_flash.cpp`.
