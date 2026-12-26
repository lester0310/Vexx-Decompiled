# DebugRenderCounters

- **Source:** `src/game/DebugRenderCounters.cpp`
- **Range:** 0x80124038-0x801240EC, 2 functions; .bss 0x8030AABC-0x8030AB48
- **Status:** Matching, 2/2

## Attempts

- 2026-12-26: was `engine_static_init_80124038`: both functions are what the compiler makes for seven global counters, so the source is only the seven counters. No raw offsets are left.
