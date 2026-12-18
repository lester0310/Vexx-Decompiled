# Recent promotion register-pin audit — 2026-11-16

Scope: the 133 game source entries currently marked `Matching` in configure.py
that were not marked `Matching` in HEAD (`501fa31`, dated 2026-11-14). This
working-tree comparison is a conservative proxy for recent November 15–16
promotions: uncommitted configuration changes have no reliable per-change date.
Each source was scanned for `asm`, `__asm`, and `__asm__` after removing comments.
This is a source-level audit, not a preprocessor or transitive-header audit.

- `src/game/fn_801b2c84.cpp`: two register pins, `p` to `r9` and `q` to
  `r11` (lines 21 and 23). It is configured Matching, but these pins violate
  the current project rule against register pins.
- `src/game/fn_80197574.cpp`: `__asm__` declarations on lines 13–14 assign
  linker symbol names to methods. They are symbol aliases, not register pins.
- The remaining 131 scanned sources contained no asm syntax after comments were
  removed, hence no explicit register pins in those files.

No source, build configuration, or dashboard status was changed by this audit.
Older already-committed Matching units were outside this recent-promotion scope.
