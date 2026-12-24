# bosses_yabu_final_encounter

## Attempts

- 2026-12-24: all 184 functions have a body (154 were exact before). The unit is built with `-mps-float`: each function that saves a float register has a frame 8 bytes larger than without it.
  Close, not exact: the list walks (`StartSpawnApproachTimers`, `fn_801BDF34`, `fn_801BEDA8`; only two `crclr` before `begin` and `end`), `fn_801BE168`, `fn_801BEB98`, `fn_801BFD4C` and `fn_801BFE6C`
  (scheduling, 2 to 10 instructions), `fn_801BEA80` (33; the twin `fn_801BDBAC` is exact, here retail copies the position field by field).
