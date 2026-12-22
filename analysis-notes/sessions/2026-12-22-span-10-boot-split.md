# Span 10: splitting the boot and video suites

`platform_gc_video_vram_suite` and `platform_boot_hardware_init_suite` each covered several original files.

**How to find a boundary.** The strings of `x_debug.hpp` ("C:/Projects/NewTech/TNT/x_files/x_debug.hpp", "OS HALTED in
DebugHalt()") come once per source file, ahead of its own constants. Repeated floats are not evidence: this compiler keeps a
constant pool per function.

| Header strings | Unit | Code | State |
|---|---|---|---|
| none | `sn_runtime_helpers` | 0x80004830-0x800049F8 | 0/10 |
| 0x80257110 | `GC_Engine` | 0x800049F8-0x800063A8 | 5/30 |
| 0x80257F00 | `GC_Font` | 0x800063A8-0x80006DD4 | 0/10 |
| 0x80257FD8 | `GC_Input` | 0x80006DD4-0x800084BC | 8/22, 9 more exact except for a constant offset |
| 0x80258108 | `GC_MemoryCard` | 0x800084BC-0x80009F5C | 0/15 |
| not checked | `GC_Video` | 0x8000C14C-0x8000CAA4 | 14/14, matched |
| 0x802586F8 | `GC_VRAM` | 0x8000CAA4-0x8000D37C | 16/17 |

**Next steps.** Finish `GC_Input` (leads in its unit page), then `GC_Font`, `GC_MemoryCard` and `GC_Engine`. Use
`-mps-float`: `GC_Video` and `GC_Input` need it; for the other three it is an assumption.
