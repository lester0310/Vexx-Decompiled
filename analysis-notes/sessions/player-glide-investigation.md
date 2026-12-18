# Player glide movement investigation

Static GameCube DOL evidence, 2026-11-02. The build DOL SHA-1 is
`8b48e23a123a4a5509f5ee924bda11bfc780b76e`. Addresses below refer to
`build/GJXP51/asm/auto_01_8016AAAC_text.s`; they are observations from the
retail slice, not runtime observations.

`CPlayerObject::CalculateGlidingMovement` spans 0x8016DF78–0x8016E194.
Its first portion computes a target angle in radians from floats at player
+0x4B0 and +0x5A8: `(-limit + (limit - -limit) * ((input + 1) * 0.5)) *
0.01745329238474369`. It chooses rotations from a quaternion at +0xF8 when
+0xF4 is nonzero, otherwise copies the three floats at +0x108. It passes the
first rotation, target, 0.05, and the integer truncation of elapsed time divided
by 0.01666666753590107 to `fn_80117474`, wraps the angle with `x_ModAngle2`,
and calls `CActor::SetRotations`. It then calls the named
`CalculateGlidingVelocity` at 0x8016AAAC and `fn_8016ADB8`, both with the
elapsed time. It reloads and wraps the angle and compares the converted angle
against half the +0x4B0 value before mode decisions.

These constants were read as big-endian float words from the DOL at
0x8027A174, 0x8027A178, 0x8027A17C, 0x8027A180 and 0x8026D6B8 respectively.
The remaining mode transitions, indirect calls, and the 0x80117474 helper's
semantics still require tracing before implementing this entire function.
The offsets and inferred input/limit roles are provisional. The existing
NonMatching fallback remains authoritative for gameplay behavior.

The angle helper at 0x80117474 performs at least one smoothing iteration,
wrapping `target - current` each time and adding `difference * fraction` to
current; it exits early on a zero difference. The final glide angle, converted
by the float at 0x8027A184, selects mode 0x22 below negative half-limit, 0x23
above positive half-limit, and 0x21 otherwise. It calls the adjusted virtual
entry at vtable offsets 0x260/0x264 only when the selected mode differs from
current, then stores the converted angle at player +0x8BC.

The angle conversion at 0x8027A184 is the DOL float 57.2957763671875
(radians to degrees). `tests/player_angle_smoothing_host.cpp` checks the
minimum one-step rule, repeated convergence, zero-difference early exit, and
wraparound using a host substitute for `x_ModAngle2`; it does not test the
retail angle wrapper or the full glide routine.

The recovered `fn_8016DF78` is compiled as NonMatching. Its host test uses
substitute callees and a host-width emulation of the adjusted virtual call;
this checks branching and call order, not GameCube ABI equivalence. In
particular, `fn_8016AAAC` is a provisional C-linkage name for an address
currently labeled `CPlayerObject::CalculateGlidingVelocity` in the symbol
map. Its binding must be resolved when source objects are linked rather than
slice fallbacks. `BuildAngles`' explicit destination is inferred from the
observed registers and must be checked against the actual compiler ABI.

## Glide velocity (0x8016AAAC–0x8016ADB8)

The input at +0x5A8 changes the speed at +0x8B8 by the magnitude of input
multiplied by +0x4B8 and elapsed time: negative input increases it, positive
input decreases it. Zero input increases speed toward 10.0 by elapsed time
when below 10.0. The speed is then clamped between 0.0 and the value at
+0x4B4. The constants at 0x8027A004 and 0x8027A008 are 0.0 and 10.0.
A debug print follows.

`CActor::ForwardInWorld` supplies a vector that is normalized and scaled to
the speed (zero vector when its length is nonpositive). Rotation is retrieved
through the same quaternion-or-stored-angle branch used by glide movement.
When its first angle is nonpositive, the velocity's vertical component is
capped above by the float at +0x4BC. Otherwise, when speed is nonpositive,
the vertical component is the larger of the existing physics vertical speed
(or zero if physics is absent) and +0x4BC. The routine creates physics if
needed and writes the resulting vector at physics +0x1C. Debug output and
exact unordered floating-point behavior still need preserving in source.

## Swimming action lookup integration boundary

The action lookup at 0x80251A60 scans the first matching action identifier at
entry offset 0x3C in 0x40-byte definitions, then returns the float at offset
0x0C of the corresponding 0x10-byte state. An empty or unmatched list returns
0.0. This is static instruction evidence. The handler stores a 32-bit pointer
at +4 immediately followed by the count at +8, so a native 64-bit pointer
fixture cannot represent that exact layout: the pointer and count overlap.
The existing swimming test substitutes this lookup. A 32-bit host runtime or
GameCube execution harness is needed to test the recovered lookup and swimming
update together without changing the target layout.
