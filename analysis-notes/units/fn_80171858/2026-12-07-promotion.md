# fn_80171858 promotion — 2026-12-07

Promoted to Matching with pure C++98 and unchanged ProDG flags.

Baseline exact verification was 84/98 despite a 99.57143 fuzzy score. The inlined rotation temporary occupied +40 rather than retail +24, and zero/absolute-delta used swapped f0/f13 registers.

Move the caller's tmp declaration after ApplyPendingTurn. This permits rot and tmp to reuse +24 at disjoint lifetimes. Reserve an unused volatile char pad[16] after rot in the helper to retain the retail 88-byte frame. Without the reservation the frame shrinks to 72 bytes.

Reuse absDelta for the later `delta - maxTurn` subtraction before storing it. Its shared lifetime restores f0 for the absolute delta and f13 for zero. The padding is never read and contributes no instructions.

Verification: stock ninja build, relocation-aware `OK fn_80171858 98/98`, asmcheck 0 asm instructions, retail DOL checksum 8b48e23a123a4a5509f5ee924bda11bfc780b76e OK. Report and dashboard regenerated.

Successful isolated candidate: $TMPDIR/vexx/cands/fn_80171858_pad0_0.cpp. Pre-edit source: /tmp/fn_80171858.before.cpp. Unrelated work was preserved.
