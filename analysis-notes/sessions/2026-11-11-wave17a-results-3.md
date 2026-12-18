# Round 17A — worktree `/tmp/vexx-r17a-3`

No unit reached MATCHED. All five stubs were rewritten against the retail
split objects (`build/GJXP51/obj/game/*.o`); all compile with 0 inline-asm
instructions (`asmcheck` TOTAL 0). `build/GJXP51/main.dol` links and
`sha1sum -c config/GJXP51/build.sha1` reports OK.

## Per-unit evidence

### fn_8015d128 — 79/79 insns, 74/79 exact opcodes
Retail body recovered completely (base ctor `fn_8012FF64(self,1)`, vtable
`lbl_802B3070` at +0x4C, name fallback `lbl_802742A8`, `fn_80130270`,
`fn_80130168` gate, two int->float stores at +0x5C/+0x60). Remaining diff is
the compiler's unsigned-int->float magic constant: our object relocates to a
local `.rodata` literal, retail relocates to `lbl_80275578`. Stop class:
named constant pool. Frame/register layout otherwise matches.

### fn_80188da8 — 72/79 insns
Body: AddPhysics guard, 12-byte copy self+0x35A0 -> physics+0x1C,
+0x37F8=0, +0xFB4/+0x3800 float constants, switch on +0x35AC with cases
0x10000/0x20000/0x40000/0x50000/0x60000/0x80000/0x90000/0xA0000 calling
`fn_800D5944(self, 164/167/170)` (164 has two arms). Our switch tree omits
the retail `cmpw`+`cmplw` compare pairs and folds the duplicate 164 arm.
Stop class: block placement / register matrix.

### fn_8019a564 — 71/79 insns
Body: base `Update__6CActorFf`, two vtable calls through self+0x260
(offset +0x310/cb +0x314) and self+0x26C (offset +0x18/cb +0x1C), then the
self+0x2B0 16-byte-entry list: accumulate dt into first entry +8, check
fn_8017FF0C(self+0x268, entry->0), set entry+0xC, erase via fn_80251C3C when
entry+8 > entry+4. Ours swaps the self/list register assignment, folds the
`size != 0` bool, and folds the fcmpu into a direct branch; frame 0x18 vs
retail 0x20. Stop class: register matrix / frame size.

### fn_801b7c10 — 30/79 insns
Body: base `fn_801CF80C`, three vtable writes at +0x260
(lbl_802C06E8 -> lbl_802BF200 -> lbl_802BE0B0), stack scratch for
`fn_80254CC8(p+0x5D4, scratch)`, flag |= 0x1000, +0x5E8=-1..+0x60C=0,
`fn_8023F044(p+0x610,0)`, two `__t8safe_ptr1Z6CActor` ctors (+0x61C/+0x628),
float/char init around +0x644..+0x666 and `fn_80254C58(p+0x650)`, final
states 2 at +0x5F4/+0x5F8. Retail's empty `for(i<6)` bdnz is self-targeting
at 0x34; ours schedules it forward, and we save r29-r31 vs retail r28-r31,
frame 0x38 vs 0x30. Stop class: frame size / register matrix / block
placement.

### player_carry_throw_angle (fn_80184420) — 78/79 insns
Body: radius/direction from lbl_8027C1C0/lbl_8027C1C4, call
FindClosestBlockingCollisionFromSphere(level=+0x58, &collision, self, 3,
self+0x48, &direction, radius); on hit copy collision+0x18 to pos, pos.y +=
abs(lbl_8031E3AC) + lbl_802A7A20, SetPosition, copy 0x68-byte CCollision to
self+0x8C8, self+0x84C=1, self+0x8C4=&self+0x8C8. Diff: retail keeps
&collision in r30 (frame 0xa8, saved r30+r31) vs ours frame 0xa0, plus
direction store order (x,y,z) and copy-pointer register matrix. Stop class:
frame size / store order / register matrix.

## Symbol fixes
None required. Every external referenced by these units already exists under
its retail name in `config/GJXP51/symbols.txt` (`__t8safe_ptr1Z6CActor`,
`FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f`,
`SetPosition__6CActorFRC7vector3`, `Update__6CActorFf`,
`AddPhysics__6CActorFv`, all `lbl_*`), so `tools/sym_fixups.json` was not
modified.

## Gate status
`verify_unit.py --all`: FAIL for all five (numbers above).
`asmcheck.py`: TOTAL asm instructions 0 for all five.
Link/sha1: `main.dol` OK, `build.sha1` OK (units remain NonMatching, so they
are not included in the linked DOL; no configure.py flips were made).
