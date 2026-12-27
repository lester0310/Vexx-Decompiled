---
unit: game/shimmer_effect
symbol: shimmer_effect
status: matched
score: 3/3
updated: 2026-12-26
levers: []
---

# shimmer_effect

Joined into [ShimmerEffectPS2](../shimmereffectps2/index.md) on 2026-12-26.

## Summary

`CShimmerEffect::Alloc`, the constructor and the destructor of `CShimmerEffectPS2`, 0x801F4284-0x801F43CC. Method table 0x802D16D8. The drawing functions are in `shimmer_effect_draw`, `PreRender` in `snapshot_filter_reset`.

## Attempts

- 2026-12-26: real classes from `CPostProcessing::CEffect` in place of the untyped functions; the compiler writes the table (56 bytes). 3/3.

## Blockers

- None.
