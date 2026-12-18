# Actor-list bridge recovery — completed to requested threshold

The user confirmed that the 85% target applies to the whole source file. `src/game/engine_actor_list_clear_bridge.cpp` now implements all ten original empty routines and scores **98.45148% unit-wide objdiff fuzzy similarity**. No empty function bodies or `Subsystem routine` markers remain. This completes recovery of this file to the requested threshold; it does not complete the other suites in the original inventory.

The source covers actor-link cleanup, particle-list construction and destruction, actor-list clearing, and vector construction, clear, pop, push and insertion. It uses ISO C++98 source and the existing per-object `tools/sym_fixups.json` mechanism for retail template symbol spellings. The final object has the same ten definition names as the retail target.

## Final measurements

Fuzzy similarity is an objdiff metric, not a verified byte-match percentage. Six functions match exactly under the relocation-aware verifier; four remain nonmatching. The file remains configured `NonMatching` and was not promoted.

| Routine | Objdiff fuzzy | Relocation-aware instruction comparison |
|---|---:|---|
| Actor-link cleanup | 100.00% | 18/18 |
| Update-vector constructor | 100.00% | 10/10 |
| Particle-list constructor | 98.21% | 9/14 |
| Particle-list clear | 100.00% | 37/37 |
| Deleting particle-list cleanup | 100.00% | 42/42 |
| Actor-list clear | 99.90% | 43/48 |
| Connection-vector pop | 100.00% | 4/4 |
| Update-vector clear | 77.00% | Size 52/56 bytes |
| Update-vector push | 99.50% | 28/30 |
| Update-vector insert | 100.00% | 20/20 |

The update-vector clear function's 77% individual fuzzy score is below 85%, but the agreed threshold is per file. Its retained source destroys each removed element and resets the end pointer. A host C++98 smoke check with 0, 1 and 4 elements verified the end-pointer reset and preservation of begin/capacity; this does not establish GameCube runtime behavior.

## Validation

- `ninja build/GJXP51/src/game/engine_actor_list_clear_bridge.o`: passes with the configured ProDG toolchain.
- `python3 tools/asmcheck.py game/engine_actor_list_clear_bridge`: zero assembly instructions.
- Fresh isolated objdiff report: 98.45148%; saved as `engine-actor-list-clear-recovery-2026-12-07-report.json` beside this note.
- `python3 tools/verify_unit.py game/engine_actor_list_clear_bridge --all`: six exact matches and four failures, as shown above. Full exact matching remains future work.
- Source audit: all ten original definitions have nonempty bodies and all retail definition names are present after standard symbol fixups.

No promotion or linked DOL SHA claim is made. The linked game continues to use the retail object for this `NonMatching` unit.
