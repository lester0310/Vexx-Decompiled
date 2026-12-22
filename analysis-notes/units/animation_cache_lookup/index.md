---
unit: game/animation_cache_lookup
symbol: fn_800FD594
status: matched
score: 2/2
updated: 2026-12-22
levers: []
---

# Animation cache lookup

The paired and single-block paths check the most recent entry before scanning the cache. A miss reuses a vacant slot, grows the live range or invokes eviction. Both paths stamp the selected entry with the request count.

## Attempts

- 2026-12-22: Stock ProDG matched 177/177 and 124/124. Shared the cache declarations with uncompressed_animation_cache and reverified all nine of its functions. Both units have zero assembly and main.dol SHA-1 passed.
