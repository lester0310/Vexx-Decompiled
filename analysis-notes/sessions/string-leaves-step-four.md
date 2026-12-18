# Step four: first string leaves linked

All four units now match exactly and are enabled as Matching:

| Source | Address | Bytes |
| --- | --- | ---: |
| x_string_data.cpp | 0x80015FAC | 8 |
| x_string_clear.cpp | 0x8001609C | 28 |
| x_string_swap.cpp | 0x800166BC | 20 |
| x_string_lower.cpp | 0x80016A48 | 60 |

Total added: 116 bytes / four functions. Current total: 39,640 / 2,440,188
matching and linked code bytes, 123 / 10,714 functions, 67 linked source units.
Full ninja build passed SHA-1 8b48e23a123a4a5509f5ee924bda11bfc780b76e.

The link issue came from emitted symbols lacking the target's suffix. The source
now defines the exact ABI symbol as an extern-C identifier. No assembly body or
post-compilation patch is used. The clear mismatch was register allocation caused
by a named local pointer; direct field expressions retain the required reload and
produce the original r11/r10/r9 sequence. Object instruction similarity alone did
not validate symbol integration: the full DOL checksum was necessary.

Evidence: evidence/string-leaf-linked-report.json and
 evidence/string-leaf-linked-manifest.json. No new native API or native runtime
integration was introduced. These are ABI-level leaves; portable class ownership
and constructor integration remain later work.

Step four's selected leaf batch is complete. Next: step five, choosing the next
bounded subsystem cluster from verified dependencies; use Sol for that choice
and Astra Medium for new storage/algorithm recovery. Luna remains suitable for
mechanical matching and checkpoint work.
