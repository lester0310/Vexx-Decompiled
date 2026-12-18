# Structural batch B — results (2026-11-11)

Worktree `/tmp/vexx-p1-a`. Build tree was unconfigured; split + configure were
run before any unit build. All four units remain `NonMatching`.

## fn_80161d70 (55/70 verify, 48/70 opcode, size now 280/280)
- Pinned `isType` to `r30`; changed `x_strlen` return to `int` (retail is a
  signed int->double conversion: `xoris 0x8000` + `0x4330` bias). Both now match.
- Remaining: frame `0x38` retail vs `0x30` ours with the same saved set
  (`stmw r29`, `f31`) and same body; conversion bias is referenced as
  `lbl_80276530` in retail but a local `.rodata` literal in ours.
- Class: frame-size + named constant pool (stop-on-sight).

## fn_8019c2ac (55/71 verify, 50/71 opcode, size 284/284)
- Re-reads `entry->actor` instead of caching it; hoisted `self+0x370` base;
  `container+4` base with `range[1]/range[2]` now reproduces
  `addi r9,r9,4; lwz 4(r9); lwz 8(r9)`.
- Remaining: scheduling only — retail hoists `addi r6,r3,0x370` after the
  constant loads (ours before), and loads `+4` then `+8` (ours `+8` then `+4`);
  register names for count/base differ.
- Class: register matrix / load order (stop-on-sight).

## player_portal_enter (size 284/280)
- Taking `&forward` through a local pointer did not change allocation.
- Retail keeps `self=r31`, `&forward=r30` and saves only `r30,r31`; ours keeps
  `self=r30`, `&forward=r31` and saves an extra `r29` (one extra instruction).
- Class: register matrix (stop-on-sight).

## fn_801bc018 (size 288/284)
- Pointer locals for `buf+2`/`buf+4` and reordering `buf[2]`/flags stores did
  not align the loop placement or store order.
- Retail pre-computes `r27=buf+4`, `r28=buf+2`, `r4=buf` before `bdnz`; our
  scheduler hoists `r27` above `bdnz` and reorders the post-call stores.
- Class: store order / stack scratch (stop-on-sight).

## Gates
No unit passed verify + asmcheck, so no link/sha1 check was run.
Token note: the unconfigured worktree required split/configure, which consumed
most of the 14-call allowance before the first codegen experiment.
