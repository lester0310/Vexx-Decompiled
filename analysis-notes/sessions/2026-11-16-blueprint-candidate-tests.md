# Candidate blueprint tests — 2026-11-16

Temporary candidates were compiled with the stock ProDG 3.9.3 compiler and the
existing unit flags (`-O2 -G0`) and compared against retail using
`tools/verify_unit.py` with `--all`. The candidates live in
`/tmp/rea-candidates/`; they are experiments, not promoted source. The register
pin test is research only: project rules prohibit pins in edited game source.

| Unit | Candidate | Verification result |
| --- | --- | --- |
| fn_8015ce34 | Inline helper for the two field stores | 25/32, first mismatch 0x28 |
| fn_8015ce34 | Placement construction with member initializer list | 25/32, first mismatch 0x28 |
| fn_80196c74 | Scope around vector computations and call | 112/108 bytes |
| fn_80196c74 | Struct wrapper for both vector temporaries | 164/108 bytes |
| fn_801ade40 | Move pinned vtable declaration to function entry, before base call | 104/112 bytes |
| fn_801b42ac | Inline zero getter | 25/29, first mismatch 0x34 |
| fn_801b42ac | Inline max helper | 25/29, first mismatch 0x34 |

No candidate achieved a match, so no candidate was promoted. The proposed port
to fn_8015cf2c and fn_8015d024 was conditional on a verified 32/32 match for
fn_8015ce34; that condition was not met. Both sibling sources remain stubs and
verify at 4/128 bytes. The existing dashboard continues to mark all six units
NonMatching. These tests do not prove that other variants of the same techniques
cannot match.
