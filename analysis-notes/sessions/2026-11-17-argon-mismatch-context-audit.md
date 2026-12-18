# Argon mismatch and prompt audit — 2026-11-17

## Current state

Fresh ProDG compilation and strict `verify_unit.py --all` checks returned `fn_801a02d0` 46/48 (`first@0048`), `fn_80161d70` 68/70 (`first@00d0`), and `fn_8019a1c0` 51/56 (`first@005c`). All three remain NonMatching in `configure.py`. The first two have the same displayed instruction forms and registers at their two remaining differences, with retail references to named constants and candidate references to local `.rodata`:

```asm
fn_801a02d0 +0x48: lis r10, lbl_8027DC00@ha   | lis r10, .rodata@ha
fn_801a02d0 +0x54: lfd f13, lbl_8027DC00@l(r10) | lfd f13, .rodata@l(r10)
fn_80161d70 +0xd0: lis r11, lbl_80276530@ha   | lis r11, .rodata@ha
fn_80161d70 +0xe0: lfd f0, lbl_80276530@l(r11) | lfd f0, .rodata@l(r11)
```

These are evidence of relocation ownership differences, not proof that the final linked bytes, addresses, and whole DOL match. Running `--allow-section-symbols` on both current object pairs still produced 46/48 and 68/70. The option permits symbol pairing in certain relocation cases; it is not a constant byte or linked-address validator. An older isolated `fn_80161d70` split experiment linked the constant to the desired address but failed the DOL hash because the then-current function still had frame mismatches; it predates the current 68/70 source. A fresh isolated linked build and all promotion gates are needed before claiming a match.

## Prompt diagnosis and fix

Argon's diagnosis of the `mismatch_context()` selection bug is confirmed for the current three object pairs: side-by-side rows have `|` markers even where instruction bytes agree because the object file positions differ. The old filter selected the prologue and did not include the first mismatch. The claim that rows lacked `/*` markers is a plausible alternative failure mode but was not what happened in these examples.

`evaluate()` previously truncated its diff to 90 lines before prompting or reporting. It now retains the full diff. `mismatch_context()` includes the complete diff when at most 160 lines; for longer diffs it selects context around verifier `first@` offsets, with a bounded fallback if no offsets are present. Real compiler checks confirmed that the generated context now includes `0x48`, `0xd0`, and `0x5c`, respectively. Multi-function verifier offsets can be ambiguous and should be inspected with the symbol name.

`attempt_history` records the model's hypothesis, score, and verifier output but not an actual source diff. Therefore the proposed richer history is reasonable, but it is not proven that this caused Qwen's control-flow rewrites. Likewise, the claims that a larger model or thinking mode would reliably solve these particular units are untested. Existing run reports contain each archived candidate and its assembly diff.

## Luna sweep

The 95%-or-higher fuzzy queue had 17 units. Sixteen completed three attempts; the final suite stopped during attempt two because the Codex account reached its usage limit. There were no promotions and no new verified score gains. The [full run report](../runs/agent-runs/2026-11-17_120223.md) contains the results, hypotheses, source paths, and assembly diffs. The dashboard fuzzy percentage is not the exact verifier score and can read 100% for a NonMatching unit.
