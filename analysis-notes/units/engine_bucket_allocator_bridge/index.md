---
unit: game/engine_bucket_allocator_bridge
symbol: engine_bucket_allocator_bridge
status: matched
score: 35/35
updated: 2026-12-21
levers: []
---

# engine_bucket_allocator_bridge

## Summary

Promote engine_bucket_allocator_bridge (35/35) and input_event_bindings (24/24)

## Attempts

- 2026-12-21: Container members, bucket pool and controller event bindings. The unit was split at 0x80250488 (still open) and 0x802505B0; input_event_bindings is built with -mps-float (8 extra frame bytes per saved float register). Result: matched, 35/35.
