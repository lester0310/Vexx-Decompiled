# Next low-complexity matching batch handoff

## Exact results

| Target | Result |
|---|---|
| `fn_801B3644` | 8/8 bytes: `38600001 4e800020`; no relocations |
| `fn_801B3780` | 8/8 bytes: `c02305ac 4e800020`; no relocations |
| `fn_801B4C20` | 20/20 bytes exact; no relocations |
| `fn_801B577C` | 20/20 bytes exact; no relocations |

`fn_801B3788` was also compiled, but remains `NonMatching`: the current
source emits a different branch layout and 44 bytes versus the retail 48
bytes. A distinct C++ control-flow hypothesis is needed; no promotion was
made.

Focused ProDG builds and object/relocation comparisons were run for all five
targets. The four exact targets are promoted in the committed configuration.
The live worktree contains unrelated unstaged configuration changes, so no
dashboard regeneration was performed.

Commit and next step:

- The four exact promotions and evidence are committed together.
- Preserve the `fn_801B3788` residual for a later control-flow pass.
- Continue with the next evidence-backed constant/accessor queue.
