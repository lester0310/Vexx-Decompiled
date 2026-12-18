# Round 18A — worktree 2 (/tmp/vexx-r18a-2)

Worktree link baseline: `ninja build/GJXP51/main.dol` OK;
`sha1sum -c config/GJXP51/build.sha1` => `build/GJXP51/main.dol: OK`.
No source edits were made, so the link baseline is unchanged.

| unit | verify | asmcheck | link | classification |
|---|---|---|---|---|
| x_string_ctors | FAIL, 8/8 functions, sizes 144/572, 124/196, 128/212, 32/540, 32/572, 32/180, 120/336, 164/404 | 0 | OK | wholesale structural mismatch: retail inlines allocator (`__nwa__FUiPCci`) + full buffer/EH construction; source calls out-of-line `reserve__Q25x_std6stringFUi`. Requires full re-decomposition, far beyond 2 experiments |
| bosses_yabu_final_encounter | FAIL, all functions | 0 | OK | un-reversed stubs: every body empty; only 4-byte `blr` funcs match (184/2632) |
| enemies_csliph_ctiktok_combat | FAIL, all functions | 0 | OK | un-reversed stubs: every body empty; only 4-byte `blr` funcs match (85/1689) |
| enemies_ccreature_core | FAIL, all functions | 0 | OK | un-reversed stubs: every body empty; only 4-byte `blr` funcs match (84/1591) |

## Notes

- `build.ninja` was a 121-line tool-only stub because `build/GJXP51/config.json`
  had not been split. `ninja build/GJXP51/config.json` + `configure.py` produced
  the full 41,844-line build graph; unit objects then build from
  `build/GJXP51/src/game/<unit>.o` (verify target remains `obj/game/<unit>.o`).
- `x_string_ctors` is not a near-match. Retail `fn_8001542C` (540 B) and
  `fn_80015058` (572 B) contain the inlined `operator new[]`/allocator path and
  the full string-buffer prologue; the source is a naive wrapper around
  out-of-line `reserve`. Matching needs the original template/EH expansion.
- The three enemy/boss units contain only generated empty bodies, so the ~5%
  dashboard figure is exactly one `blr` per 4-byte function, not real matches.
- No class-5 (`::`/`,`/`<`) relocation was reached, so `tools/sym_fixups.json`
  was left untouched.
- Shell budget: 14 used (13 investigation/build + 1 final link gate).
  Codegen experiments: 0 per unit (first build classified each as unrecoverable
  within the 2-experiment cap).
