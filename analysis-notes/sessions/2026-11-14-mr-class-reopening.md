# Reopened pointer-`mr` blocker class

The prior playbook marked the extra pointer `mr` after a booleanized null test
as closed for the installed ProDG v1.76 front end. The `fn_80196f8c` exact
match and the supplied Argon analysis provide a supported reason to reopen
that classification: `cse.c` can fold a pointer copy when the source pseudo's
`REGNO_LAST_UID` dies too early, while a shared function-scope temporary can
keep the copy alive until later allocation passes.

Affected registry entries are `fn_80196b10`, `fn_801ad12c`, `fn_801ad038`,
`fn_8019a1c0`, and `fn_80193624`. Their current deltas remain respectively
120/124, 260/264, 240/244, 220/224, and 140/144 bytes; none is promoted by
this note. The entries are reopened as testable `cse1`/`REGNO_LAST_UID`
hypotheses, not claimed matches.

For `fn_801a7a48`, the recommended explicit guards, retail-shaped load order,
and stack padding were tested with ProDG. `tools/fdiff.py --no-color --all
game/fn_801a7a48` reports 28/35 opcode matches with both target and candidate
at 140 bytes and a 0x30-byte frame. The seven residual differences are the
f30/f31 allocation swap plus branch relocation differences. Replacing the
threshold with literal `0.0f` flips the registers but introduces local
`.rodata` relocations, so the exact linked match is not established and the
unit remains `NonMatching`.
