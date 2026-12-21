---
unit: player_glide_velocity
symbol: CPlayerObject::CalculateGlidingVelocity
status: matched
score: 195/195
updated: 2026-12-21
levers: [mps-float, float-literals-own-rodata, direct-struct-copy]
---

# player_glide_velocity — CPlayerObject::CalculateGlidingVelocity

Single function at `0x8016AAAC..0x8016ADB8` (780 B, splits.txt line ~1249).
Source `src/game/player_glide_velocity.cpp` currently defines it as the free
function `fn_8016AAAC`; `verify_unit` matches by position and reports the retail
name `CPlayerObject::CalculateGlidingVelocity`. Configured `NonMatching`
(configure.py:410).

## State (2026-12-20, superseded by the 2026-12-21 match)

The existing source is a **largely faithful** reconstruction, not a stub. It
compiles to **668/780** bytes. Mapping the full retail disassembly
(`$TMPDIR/glide.asm`, 228 insns) against the source confirms the logic and
offsets line up:

- input `this+0x5A8` (1448), speed `this+0x8B8` (2232), accel `this+0x4B8`
  (1208), max `this+0x4B4` (1204), vertical limit `this+0x4BC` (1212).
- Speed branches: `input < 0 → speed += -input*accel*elapsed`;
  `input > 0 → speed -= input*accel*elapsed`; `input == 0 → speed += elapsed`
  clamped to 10.0. Then clamp `speed ≥ 0` and `speed ≤ max`.
- `ForwardInWorld__6CActorCFv` + `x_sqrt__Ff` length, `scale = speed/length`
  (0 if len ≤ 0), velocity = forward·scale.
- Two `CDebugI::PrintToScreen` (`fn_802269B0`) calls with
  `lbl_80309C0C`/`lbl_80279FE8`/`lbl_80279FF4`.
- `BuildAngles__15CSchizoRotation` (if `this+0xF4`) else rotation at
  `this+0x108`; vertical-limit branch; `AddPhysics__6CActorFv`; store velocity
  to `physics+0x1C`.

## Divergence (objdiff)

1. **Constant references — dominant mismatch.** The source uses literals
   (`0.0f/10.0f/300.0f/320.0f`), so the compiler emits **local `.rodata`**
   slots. Retail instead references **external** `lbl_8027A004 / _008 / _00C /
   _010` (values 0.0 / 10.0 / 300.0 / 320.0). Six constant operands differ.
2. **Frame**: retail `-88` vs ours `-80`.
3. **Register allocation / scheduling**: different FPR/GPR plan and branch
   ordering (e.g. retail keeps `lbl_8027A004` in `f11` across the speed
   branches; ours reloads).

## Blocker (disproved 2026-12-21)

- **rodata-constant-ownership**: `lbl_8027A004..010` are undefined (`U`) in
  every game object and absent from `build.ninja`/`splits.txt` — they live in a
  shared rodata region at `0x8027A0xx`. Wiring the source to reference them
  (instead of literals) requires placing/owning that rodata, the same blocker
  class as `fn_80175754` (shared `auto_03` pool). Until then, switching to the
  labels risks an unresolved-symbol link or a fractured pool.
- Register-allocation / frame matching is hard-matching territory.

## Attempts

- 2026-12-20: captured + mapped the full retail disassembly; confirmed logic is
  faithful and the residual is constant-reference ownership + allocator. **No
  source change landed** (constant wiring is unsafe without pool ownership).
  Best next lever: establish ownership of the `0x8027A004..010` constants, then
  swap literals → label references.
- 2026-12-21: **matched, 195/195, DOL SHA-1 OK.** The rodata blocker was not
  real: keep the constants as literals and give the unit its own `.rodata`
  split (`0x8027A004..0x8027A014`). Other levers:
  - `-mps-float` gives the retail `-88` frame.
  - One `float zero` local shared by the stick tests and the `Max` keeps 0.0 in
    a register across the speed branches.
  - The final velocity copy is a direct struct assignment. Going through an
    inline taking `const vector3&` loses the `addi r10 / mr r29,r10` address reuse.
  - `float speed = m_glideSpeed + elapsed; elapsed = speed;` fixes the operand
    order of `fadds f1,f0,f1`; assigning straight to `elapsed` swaps it.
