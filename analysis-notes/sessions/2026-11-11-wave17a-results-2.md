# Round 17A (worktree r17a-2) — results

All five units reconstructed from the retail split objects, built, and compared.
None reached a green verify within the 2-experiment cap; each fell into a
stop-on-sight class. `tools/asmcheck.py` total for the five units = **0**.

## fn_8017d548 (0x134 / 77 insns)

Reconstructed: quaternion->vector3 setup via
`BuildAngles__15CSchizoRotationFRC10quaternion` / inline copy, `x_atan2__Fff`
+ `lbl_8027A700`, `SetRotations__6CActorFRC7radian3`, `AddPhysics__6CActorFv`,
three float clears on the `0x114` physics pointer, a 104-byte block copy
(`struct { int words[26]; }` — verified against the compiler to produce the
retail `li r7,96 / addic. r7,r7,-24` loop), then a vtable call at
object+0x260/0x264 with arg 230.

- Exp 1: 21/77, first@0x20 (branch polarity/block order).
- Exp 2 (branch inverted): 25/77, first@0x30; block placement now right but the
  copy path materialises an extra `addi r11,r1,8` address base and retail keeps
  `264(r31)` loads direct → **register matrix**.
- Blocker: register matrix / block placement.

## fn_80170598 (0x138 / 78 insns)

Reconstructed: `p = *(char**)(this+0xA90)`; guard
`(*(u32*)(p+0x21C) | *(u32*)(p+0x220)) & 0x400`; `vector3 v = this[0x48]`,
`d = p[0x48] - this[0x3880]`, `v += d`, `SetPosition__6CActorFRC7vector3`;
`this[0x3880] = p[0x48]`; then `fn_800D2ACC` vtable call at vt+0x100/0x104 and,
when non-zero, `this` vtable call (arg 80).

- Exp 1: 292/312, locals in wrong stack slots.
- Exp 2 (declare/assign `d` before `v`): 304/312 — slots now correct
  (d@r1+8, v@r1+24). Retail keeps `this+0x3880` in **r30** (`stmw r30,40`);
  ours addresses from r31 → **register matrix** (missing r30 save).
- Blocker: register matrix (r30 base register / prologue stmw).

## fn_80172058 (0x138 / 78 insns)

Reconstructed: `if (this[0xD30] == 0) { flags &= ~0x01000000; vcall(1); return; }`
then `fn_8016A638`, `fn_801934FC(this, this[0x2A4]*lbl_8027A33C*dt)`,
`fn_8016A2E8(this,0,this+0x940)`, `a=fn_8016A064(this,dt)`,
`this[0x848]=fn_8016B604(this)`, `this[0x848]*=fn_8017F8D8(this)`,
`fn_80169CA0(this,dt,a)`, `if (this[0x848] > this[0x458]) vcall(9)`, then
`this[0x84C]==0 ? fn_8017A820(this,0) : fn_8017E384(this)`.

- Exp 1: 67/78, first@0 — mask constant was off.
- Exp 2 (mask fixed to `~0x01000000`): 68/78, first@0 — **retail frame 48 vs
  ours 32**, identical saved set (r31, f30, f31) and identical body.
- Blocker: frame size (retail has 16 B of unreferenced frame; same saved set).

## text_iterator_format (fn_801A0E30, 0x134 / 77 insns)

Reconstructed the full constructor: `fn_801A0D74`, `SetActive__6CActorFi(1)`,
the 12-float default block (lbl_8027DE5C..74), `fn_801A2EF8`,
`fn_800D6450(this,115)`, `AddPublicSetting(this,0x80000)`, `flags |= 0x2000`,
the 0x26C/0x27C second pass, `lbl_8032084C` / `m_MaximumTextWidth` stores and
two `fn_80124384(g_Game->0xA4, &lbl_80274928/48)` results into `lbl_80320850/54`.

- Exp 1: 316/308 (extra 0x26C/0x270 default stores).
- Exp 2 (default stores removed): 41/77, first@0x28 — size now exact 308 B,
  prologue matches; the constant-load/store order in the 12-float block differs
  (retail `lis` order 64,68,6C,70,5C,60,74 vs ours).
- Blocker: register matrix / store order in the initialiser block.

## text_iterator_advance (fn_801A0C3C, 0x138 / 78 insns)

Same constructor shape as `text_iterator_format`, with
`__ct__6CActorFv_800BA1C4` as base ctor, vtable store `lbl_802B7CF0` at
object+0x260, constants lbl_8027DE38..58, and `return this`.

- Exp 1: 320/312 (extra default stores).
- Exp 2: 41/78, first@0x20 — size exact 312 B; same store-order/register
  divergence in the initialiser block.
- Blocker: register matrix / store order in the initialiser block.

## Notes

- No `sym_fixups.json` changes were needed: every retail relocation symbol
  (`BuildAngles__15CSchizoRotationFRC10quaternion`, `x_atan2__Fff`,
  `SetRotations__6CActorFRC7radian3`, `AddPhysics__6CActorFv`,
  `SetPosition__6CActorFRC7vector3`, `AddPublicSetting__6CActorFQ26CActor17PublicSettingType`,
  `m_MaximumTextWidth__19CTextMessageHandler`, `lbl_*`) is already a valid
  identifier.
- The 104-byte block copy in `fn_8017d548` was validated against the actual
  ProDG compiler with a throw-away TU: a `struct { int words[26]; }` assignment
  reproduces the retail `li r7,96 / addic. r7,r7,-24` loop exactly.
- Sources in `src/game/` were left in the closest reconstructed state found
  (all units remain NonMatching).
