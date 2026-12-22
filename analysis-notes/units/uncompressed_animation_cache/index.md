---
unit: game/uncompressed_animation_cache
symbol: Install__21UncompressedAnimationFUiUi
status: matched
score: 9/9
updated: 2026-12-22
levers: []
---

# Uncompressed animation cache

The cache owns a 28-byte entry array and a defragmenting memory manager. Eviction assumes an eligible entry exists. The manager callback invokes eviction with the supplied cache pointer. Field names are inferred.

## Attempts

- 2026-12-22: Stock ProDG verified 9/9 (330 instructions) with zero assembly. Reusing the scan pointer for the selected slot matched eviction. A reference to the installed cache kept the global address across allocation. A post-decrement loop matched entry initialization.
- 2026-12-22: Retail DOL checksum passed. Dashboard and pending list regenerated.
- 2026-12-22: Shared the layout with animation_cache_lookup. The lookup paths establish that offset 0 counts requests and offset 20 holds the recent entry. Reverified 9/9.
