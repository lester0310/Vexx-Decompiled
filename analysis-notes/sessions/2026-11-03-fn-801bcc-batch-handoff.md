# BCC batch matching handoff

## Targets and exact results

| Target | Retail size | Result |
|---|---:|---|
| `fn_801BCCA8` | 8 bytes | `38600001 4e800020`, exact text match; no relocations |
| `fn_801BCCB0` | 56 bytes | Exact text and relocation match |
| `fn_801BCCE8` | 8 bytes | `38600000 4e800020`, exact text match; no relocations |
| `fn_801BCCF0` | 76 bytes | Exact text and three relocation-symbol match |
| `fn_801BCD3C` | 32 bytes | Exact text and `CGeneralAi::ResetTargets` relocation match |

All five units compile with ProDG 3.9.3 through their focused `ninja
build/GJXP51/src/game/<unit>.o` targets. The three previously stubbed bodies
were reconstructed in ISO C++98 without inline assembly. The five per-function
evidence notes contain the retail behavior and byte/relocation details.

## Commit and worktree state

- Commit: `a80687e` (`Match five BCC subsystem routines`)
- The worktree still contains unrelated user changes. In particular,
  `configure.py` has a pre-existing unstaged version that shows these five
  entries as `NonMatching`, while the committed version promotes them to
  `Matching`; that user-owned change was preserved rather than overwritten.
- Because the live worktree configuration masks the committed statuses, the
  generated dashboard remains at its prior `167 / 1936` configured count and
  was not falsely advanced. The committed source/config/evidence milestone is
  still exact and is visible in the commit.

## Next step

Resolve or reconcile the pre-existing `configure.py` worktree changes before
regenerating the dashboard from the committed five-function configuration.
Then continue with the next evidence-backed leaf/accessor queue.
