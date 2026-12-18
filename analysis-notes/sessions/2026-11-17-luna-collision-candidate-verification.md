# Luna collision candidate verification — 2026-11-17

## Conclusion

The `CPartInfo` zero-initialization part of `collision_part_ctor` attempt 1 is supported by retail assembly: it stores the 0.0f pool value to all six fields at offsets 0x00 through 0x14. DOL address `0x8026e214` contains `00000000`, the bytes for +0.0f. This six-store change has been applied to game source. Its constructor grew from 56/92 to 88/92 bytes, but it is not an instruction match: store order, register allocation, and constant relocations differ. Other functions remain at their baseline sizes. The unit is still NonMatching.

The outer constructor portion of Luna's candidate is not safe to adopt as written. It zeroes offsets 0x00–0x14 on the outer object, while retail zeroes the embedded `CPartInfo` at outer offsets 0x04–0x18. Its compiled vtable store is at 0x28 while retail uses 0x34, and retail writes the kind at 0x20 after `Initialize`; the candidate writes at 0x18 before the call. This signals an incorrect class layout or declaration. Candidate 2's extra vtable field did not improve emitted sizes and is not evidence of the layout.

The `collision_part_test` candidates are not verified as behaviorally equivalent. For `fn_801227C0`, retail calls a vtable entry through `self+0x34`, adjusts `this` via the halfword at vtable+0x28, and compares a float result against the zero constant at `lbl_8026E220`. Luna emits a direct call to a declared bool `ContainsPoint` and returns its integer result. For `fn_8012280C`, retail calls a vtable entry at +0x40/+0x44 with a stack temporary; Luna emits a direct method call without that setup. Both candidates are 32 bytes versus retail 76 and 60. Their larger sizes than the 8-byte stubs are not proof of improved semantics. Game source remains unchanged for this unit.

## Verification

Canonical ProDG `tools/wibo .../ngccc.exe` was used for each source. Current `collision_part_ctor` verification: `fn_80122640` 1/2; `CPartInfo` size 88/92; outer constructor 76/156; destructor 88/100. It remains NonMatching. `collision_part_test` baseline and both candidates retain the `Initialize` 5/7 result, while the other two functions have the size mismatches above. The per-unit agent score is partial when functions fail size checks.

## Retail and candidate assembly evidence

```asm
# Retail CPartInfo (selected offsets from unit)
0x38 lfs  f0, lbl_8026E214@l(r8)  # +0.0f
0x3c stfs f0, 0x08(r9)
0x40 stfs f0, 0x04(r9)
0x44 stfs f0, 0x00(r9)
0x48 stfs f0, 0x04(r10)           # r10 = r9 + 0x0c
0x4c stfs f0, 0x08(r10)
0x50 stfs f0, 0x0c(r9)

# Retail fn_801227C0 (selected)
lwz r9, 0x34(r3)
lha r0, 0x28(r9)
lwz r9, 0x2c(r9)
add r3, r3, r0
mtlr r9
blrl
# loads 0.0f, compares float return and materializes bool

# Luna candidate fn_801227C0 (selected)
bl ContainsPoint__C14CCollisionPartRC7vector3
# returns the direct call's result
```

## Applied source change

```diff
--- /tmp/collision_part_ctor_before_bounds.cpp	2026-11-17 15:53:08.501841359 -0600
+++ /home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/collision_part_ctor.cpp	2026-11-17 15:52:29.441536302 -0600
@@ -53,6 +53,12 @@
 
 CCollisionPart::CPartInfo::CPartInfo()
 {
+    m_BoundsMin[0] = 0.0f;
+    m_BoundsMin[1] = 0.0f;
+    m_BoundsMin[2] = 0.0f;
+    m_BoundsMax[0] = 0.0f;
+    m_BoundsMax[1] = 0.0f;
+    m_BoundsMax[2] = 0.0f;
     m_Kind = 0;
     m_Flags = 0x78;
     m_PartIndex = -1;
```

## Full assembly comparisons

### collision_part_test_review_1

```text
.include "macros.inc"								.include "macros.inc"
.file "collision_part_test.cpp"						      |	.file "20261117_154503_503658_attempt1_compile0.cpp"

# 0x00000000..0x000000A4 | size: 0xA4					      |	# 0x00000000..0x0000005C | size: 0x5C
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x1C							# .text:0x0 | size: 0x1C
# CCollisionPart::Initialize()						      |	# CCollisionPart::Initialize
.fn Initialize__14CCollisionPartFv, global				      |	.fn Initialize__14CCollisionPart, global
/* 00000000 00000040  3D 20 00 00 */	lis r9, lbl_8026E21C@ha		      |	/* 00000000 000001AC  3D 20 00 00 */	lis r9, .rodata@ha
/* 00000004 00000044  38 00 00 01 */	li r0, 0x1			      |	/* 00000004 000001B0  38 00 00 01 */	li r0, 0x1
/* 00000008 00000048  C0 09 00 00 */	lfs f0, lbl_8026E21C@l(r9)	      |	/* 00000008 000001B4  C0 09 00 00 */	lfs f0, .rodata@l(r9)
/* 0000000C 0000004C  98 03 00 31 */	stb r0, 0x31(r3)		      |	/* 0000000C 000001B8  98 03 00 31 */	stb r0, 0x31(r3)
/* 00000010 00000050  D0 03 00 2C */	stfs f0, 0x2c(r3)		      |	/* 00000010 000001BC  D0 03 00 2C */	stfs f0, 0x2c(r3)
/* 00000014 00000054  98 03 00 30 */	stb r0, 0x30(r3)		      |	/* 00000014 000001C0  98 03 00 30 */	stb r0, 0x30(r3)
/* 00000018 00000058  4E 80 00 20 */	blr				      |	/* 00000018 000001C4  4E 80 00 20 */	blr
.endfn Initialize__14CCollisionPartFv					      |	.endfn Initialize__14CCollisionPart

# .text:0x1C | size: 0x4C						      |	# .text:0x1C | size: 0x20
.fn fn_801227C0, global								.fn fn_801227C0, global
/* 0000001C 0000005C  94 21 FF F8 */	stwu r1, -0x8(r1)		      |	/* 0000001C 000001C8  94 21 FF F8 */	stwu r1, -0x8(r1)
/* 00000020 00000060  7C 08 02 A6 */	mflr r0				      |	/* 00000020 000001CC  7C 08 02 A6 */	mflr r0
/* 00000024 00000064  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 00000024 000001D0  90 01 00 0C */	stw r0, 0xc(r1)
/* 00000028 00000068  81 23 00 34 */	lwz r9, 0x34(r3)		      |	/* 00000028 000001D4  48 00 00 01 */	bl ContainsPoint__C14CCollisionPartRC
/* 0000002C 0000006C  A8 09 00 28 */	lha r0, 0x28(r9)		      |	/* 0000002C 000001D8  80 01 00 0C */	lwz r0, 0xc(r1)
/* 00000030 00000070  81 29 00 2C */	lwz r9, 0x2c(r9)		      |	/* 00000030 000001DC  7C 08 03 A6 */	mtlr r0
/* 00000034 00000074  7C 63 02 14 */	add r3, r3, r0			      |	/* 00000034 000001E0  38 21 00 08 */	addi r1, r1, 0x8
/* 00000038 00000078  7D 28 03 A6 */	mtlr r9				      |	/* 00000038 000001E4  4E 80 00 20 */	blr
/* 0000003C 0000007C  4E 80 00 21 */	blrl				      <
/* 00000040 00000080  3D 20 00 00 */	lis r9, lbl_8026E220@ha		      <
/* 00000044 00000084  C0 09 00 00 */	lfs f0, lbl_8026E220@l(r9)	      <
/* 00000048 00000088  FF 81 00 00 */	fcmpu cr7, f1, f0		      <
/* 0000004C 0000008C  4F FE E3 82 */	cror cr7un, cr7eq, cr7lt	      <
/* 00000050 00000090  7C 60 00 26 */	mfcr r3				      <
/* 00000054 00000094  54 63 07 FE */	clrlwi r3, r3, 31		      <
/* 00000058 00000098  80 01 00 0C */	lwz r0, 0xc(r1)			      <
/* 0000005C 0000009C  7C 08 03 A6 */	mtlr r0				      <
/* 00000060 000000A0  38 21 00 08 */	addi r1, r1, 0x8		      <
/* 00000064 000000A4  4E 80 00 20 */	blr				      <
.endfn fn_801227C0								.endfn fn_801227C0

# .text:0x68 | size: 0x3C						      |	# .text:0x3C | size: 0x20
.fn fn_8012280C, global								.fn fn_8012280C, global
/* 00000068 000000A8  94 21 FF E8 */	stwu r1, -0x18(r1)		      |	/* 0000003C 000001E8  94 21 FF F8 */	stwu r1, -0x8(r1)
/* 0000006C 000000AC  7C 08 02 A6 */	mflr r0				      |	/* 00000040 000001EC  7C 08 02 A6 */	mflr r0
/* 00000070 000000B0  90 01 00 1C */	stw r0, 0x1c(r1)		      |	/* 00000044 000001F0  90 01 00 0C */	stw r0, 0xc(r1)
/* 00000074 000000B4  81 23 00 34 */	lwz r9, 0x34(r3)		      |	/* 00000048 000001F4  48 00 00 01 */	bl TestIntersectionWithSphere__C14CCo
/* 00000078 000000B8  7C 85 23 78 */	mr r5, r4			      |	/* 0000004C 000001F8  80 01 00 0C */	lwz r0, 0xc(r1)
/* 0000007C 000000BC  38 81 00 08 */	addi r4, r1, 0x8		      |	/* 00000050 000001FC  7C 08 03 A6 */	mtlr r0
/* 00000080 000000C0  A8 09 00 40 */	lha r0, 0x40(r9)		      |	/* 00000054 00000200  38 21 00 08 */	addi r1, r1, 0x8
/* 00000084 000000C4  81 29 00 44 */	lwz r9, 0x44(r9)		      |	/* 00000058 00000204  4E 80 00 20 */	blr
/* 00000088 000000C8  7C 63 02 14 */	add r3, r3, r0			      <
/* 0000008C 000000CC  7D 28 03 A6 */	mtlr r9				      <
/* 00000090 000000D0  4E 80 00 21 */	blrl				      <
/* 00000094 000000D4  80 01 00 1C */	lwz r0, 0x1c(r1)		      <
/* 00000098 000000D8  7C 08 03 A6 */	mtlr r0				      <
/* 0000009C 000000DC  38 21 00 18 */	addi r1, r1, 0x18		      <
/* 000000A0 000000E0  4E 80 00 20 */	blr				      <
.endfn fn_8012280C								.endfn fn_8012280C
									      >
									      >	# 0x00000000..0x00000004 | size: 0x4
									      >	.rodata
									      >	.balign 4
									      >		.4byte 0xBF800000

```

### collision_part_test_review_2

```text
.include "macros.inc"								.include "macros.inc"
.file "collision_part_test.cpp"						      |	.file "20261117_154513_660089_attempt2_compile0.cpp"

# 0x00000000..0x000000A4 | size: 0xA4					      |	# 0x00000000..0x0000005C | size: 0x5C
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x1C							# .text:0x0 | size: 0x1C
# CCollisionPart::Initialize()						      |	# CCollisionPart::Initialize
.fn Initialize__14CCollisionPartFv, global				      |	.fn Initialize__14CCollisionPart, global
/* 00000000 00000040  3D 20 00 00 */	lis r9, lbl_8026E21C@ha		      |	/* 00000000 000001AC  3D 20 00 00 */	lis r9, .rodata@ha
/* 00000004 00000044  38 00 00 01 */	li r0, 0x1			      |	/* 00000004 000001B0  38 00 00 01 */	li r0, 0x1
/* 00000008 00000048  C0 09 00 00 */	lfs f0, lbl_8026E21C@l(r9)	      |	/* 00000008 000001B4  C0 09 00 00 */	lfs f0, .rodata@l(r9)
/* 0000000C 0000004C  98 03 00 31 */	stb r0, 0x31(r3)		      |	/* 0000000C 000001B8  98 03 00 31 */	stb r0, 0x31(r3)
/* 00000010 00000050  D0 03 00 2C */	stfs f0, 0x2c(r3)		      |	/* 00000010 000001BC  D0 03 00 2C */	stfs f0, 0x2c(r3)
/* 00000014 00000054  98 03 00 30 */	stb r0, 0x30(r3)		      |	/* 00000014 000001C0  98 03 00 30 */	stb r0, 0x30(r3)
/* 00000018 00000058  4E 80 00 20 */	blr				      |	/* 00000018 000001C4  4E 80 00 20 */	blr
.endfn Initialize__14CCollisionPartFv					      |	.endfn Initialize__14CCollisionPart

# .text:0x1C | size: 0x4C						      |	# .text:0x1C | size: 0x20
.fn fn_801227C0, global								.fn fn_801227C0, global
/* 0000001C 0000005C  94 21 FF F8 */	stwu r1, -0x8(r1)		      |	/* 0000001C 000001C8  94 21 FF F8 */	stwu r1, -0x8(r1)
/* 00000020 00000060  7C 08 02 A6 */	mflr r0				      |	/* 00000020 000001CC  7C 08 02 A6 */	mflr r0
/* 00000024 00000064  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 00000024 000001D0  90 01 00 0C */	stw r0, 0xc(r1)
/* 00000028 00000068  81 23 00 34 */	lwz r9, 0x34(r3)		      |	/* 00000028 000001D4  48 00 00 01 */	bl ContainsPoint__C14CCollisionPartRC
/* 0000002C 0000006C  A8 09 00 28 */	lha r0, 0x28(r9)		      |	/* 0000002C 000001D8  80 01 00 0C */	lwz r0, 0xc(r1)
/* 00000030 00000070  81 29 00 2C */	lwz r9, 0x2c(r9)		      |	/* 00000030 000001DC  7C 08 03 A6 */	mtlr r0
/* 00000034 00000074  7C 63 02 14 */	add r3, r3, r0			      |	/* 00000034 000001E0  38 21 00 08 */	addi r1, r1, 0x8
/* 00000038 00000078  7D 28 03 A6 */	mtlr r9				      |	/* 00000038 000001E4  4E 80 00 20 */	blr
/* 0000003C 0000007C  4E 80 00 21 */	blrl				      <
/* 00000040 00000080  3D 20 00 00 */	lis r9, lbl_8026E220@ha		      <
/* 00000044 00000084  C0 09 00 00 */	lfs f0, lbl_8026E220@l(r9)	      <
/* 00000048 00000088  FF 81 00 00 */	fcmpu cr7, f1, f0		      <
/* 0000004C 0000008C  4F FE E3 82 */	cror cr7un, cr7eq, cr7lt	      <
/* 00000050 00000090  7C 60 00 26 */	mfcr r3				      <
/* 00000054 00000094  54 63 07 FE */	clrlwi r3, r3, 31		      <
/* 00000058 00000098  80 01 00 0C */	lwz r0, 0xc(r1)			      <
/* 0000005C 0000009C  7C 08 03 A6 */	mtlr r0				      <
/* 00000060 000000A0  38 21 00 08 */	addi r1, r1, 0x8		      <
/* 00000064 000000A4  4E 80 00 20 */	blr				      <
.endfn fn_801227C0								.endfn fn_801227C0

# .text:0x68 | size: 0x3C						      |	# .text:0x3C | size: 0x20
.fn fn_8012280C, global								.fn fn_8012280C, global
/* 00000068 000000A8  94 21 FF E8 */	stwu r1, -0x18(r1)		      |	/* 0000003C 000001E8  94 21 FF F8 */	stwu r1, -0x8(r1)
/* 0000006C 000000AC  7C 08 02 A6 */	mflr r0				      |	/* 00000040 000001EC  7C 08 02 A6 */	mflr r0
/* 00000070 000000B0  90 01 00 1C */	stw r0, 0x1c(r1)		      |	/* 00000044 000001F0  90 01 00 0C */	stw r0, 0xc(r1)
/* 00000074 000000B4  81 23 00 34 */	lwz r9, 0x34(r3)		      |	/* 00000048 000001F4  48 00 00 01 */	bl TestIntersectionWithSphere__C14CCo
/* 00000078 000000B8  7C 85 23 78 */	mr r5, r4			      |	/* 0000004C 000001F8  80 01 00 0C */	lwz r0, 0xc(r1)
/* 0000007C 000000BC  38 81 00 08 */	addi r4, r1, 0x8		      |	/* 00000050 000001FC  7C 08 03 A6 */	mtlr r0
/* 00000080 000000C0  A8 09 00 40 */	lha r0, 0x40(r9)		      |	/* 00000054 00000200  38 21 00 08 */	addi r1, r1, 0x8
/* 00000084 000000C4  81 29 00 44 */	lwz r9, 0x44(r9)		      |	/* 00000058 00000204  4E 80 00 20 */	blr
/* 00000088 000000C8  7C 63 02 14 */	add r3, r3, r0			      <
/* 0000008C 000000CC  7D 28 03 A6 */	mtlr r9				      <
/* 00000090 000000D0  4E 80 00 21 */	blrl				      <
/* 00000094 000000D4  80 01 00 1C */	lwz r0, 0x1c(r1)		      <
/* 00000098 000000D8  7C 08 03 A6 */	mtlr r0				      <
/* 0000009C 000000DC  38 21 00 18 */	addi r1, r1, 0x18		      <
/* 000000A0 000000E0  4E 80 00 20 */	blr				      <
.endfn fn_8012280C								.endfn fn_8012280C
									      >
									      >	# 0x00000000..0x00000004 | size: 0x4
									      >	.rodata
									      >	.balign 4
									      >		.4byte 0xBF800000

```

### collision_part_ctor_review_1

```text
.include "macros.inc"								.include "macros.inc"
.file "collision_part_ctor.cpp"						      |	.file "20261117_154546_833737_attempt1_compile0.cpp"

# 0x00000000..0x00000164 | size: 0x164					      |	# 0x00000000..0x00000124 | size: 0x124
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x8								# .text:0x0 | size: 0x8
.fn fn_80122640, global								.fn fn_80122640, global
/* 00000000 00000040  D0 23 00 2C */	stfs f1, 0x2c(r3)		      |	/* 00000000 00000240  D0 23 00 20 */	stfs f1, 0x20(r3)
/* 00000004 00000044  4E 80 00 20 */	blr				      |	/* 00000004 00000244  4E 80 00 20 */	blr
.endfn fn_80122640								.endfn fn_80122640

# .text:0x8 | size: 0x5C						      |	# .text:0x8 | size: 0x58
# CCollisionPart::CPartInfo::CPartInfo()				      |	.fn __Q214CCollisionPart9CPartInfo, global
.fn __ct__Q214CCollisionPart9CPartInfoFv, global			      |	/* 00000008 00000248  7C 69 1B 78 */	mr r9, r3
/* 00000008 00000048  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 0000000C 0000024C  38 00 00 00 */	li r0, 0x0
/* 0000000C 0000004C  7C 69 1B 78 */	mr r9, r3			      |	/* 00000010 00000250  39 60 00 78 */	li r11, 0x78
/* 00000010 00000050  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 00000014 00000254  98 09 00 1C */	stb r0, 0x1c(r9)
/* 00000014 00000054  38 00 00 00 */	li r0, 0x0			      |	/* 00000018 00000258  99 69 00 1D */	stb r11, 0x1d(r9)
/* 00000018 00000058  39 60 00 78 */	li r11, 0x78			      |	/* 0000001C 0000025C  3D 40 00 00 */	lis r10, .rodata@ha
/* 0000001C 0000005C  98 09 00 1C */	stb r0, 0x1c(r9)		      |	/* 00000020 00000260  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string
/* 00000020 00000060  91 49 00 24 */	stw r10, 0x24(r9)		      |	/* 00000024 00000264  C0 0A 00 00 */	lfs f0, .rodata@l(r10)
/* 00000024 00000064  3D 00 00 00 */	lis r8, lbl_8026E214@ha		      |	/* 00000028 00000268  81 0B 00 00 */	lwz r8, m_EmptyData__Q25x_std6string@
/* 00000028 00000068  99 69 00 1D */	stb r11, 0x1d(r9)		      |	/* 0000002C 0000026C  39 40 FF FF */	li r10, -0x1
/* 0000002C 0000006C  39 49 00 0C */	addi r10, r9, 0xc		      |	/* 00000030 00000270  38 00 00 00 */	li r0, 0x0
/* 00000030 00000070  38 00 FF FF */	li r0, -0x1			      |	/* 00000034 00000274  D0 09 00 14 */	stfs f0, 0x14(r9)
/* 00000034 00000074  39 60 00 00 */	li r11, 0x0			      |	/* 00000038 00000278  B1 49 00 1A */	sth r10, 0x1a(r9)
/* 00000038 00000078  C0 08 00 00 */	lfs f0, lbl_8026E214@l(r8)	      |	/* 0000003C 0000027C  90 09 00 20 */	stw r0, 0x20(r9)
/* 0000003C 0000007C  D0 09 00 08 */	stfs f0, 0x8(r9)		      |	/* 00000040 00000280  91 09 00 24 */	stw r8, 0x24(r9)
/* 00000040 00000080  D0 09 00 04 */	stfs f0, 0x4(r9)		      |	/* 00000044 00000284  D0 09 00 00 */	stfs f0, 0x0(r9)
/* 00000044 00000084  D0 09 00 00 */	stfs f0, 0x0(r9)		      |	/* 00000048 00000288  D0 09 00 04 */	stfs f0, 0x4(r9)
/* 00000048 00000088  D0 0A 00 04 */	stfs f0, 0x4(r10)		      |	/* 0000004C 0000028C  D0 09 00 08 */	stfs f0, 0x8(r9)
/* 0000004C 0000008C  D0 0A 00 08 */	stfs f0, 0x8(r10)		      |	/* 00000050 00000290  D0 09 00 0C */	stfs f0, 0xc(r9)
/* 00000050 00000090  D0 09 00 0C */	stfs f0, 0xc(r9)		      |	/* 00000054 00000294  D0 09 00 10 */	stfs f0, 0x10(r9)
/* 00000054 00000094  B0 09 00 1A */	sth r0, 0x1a(r9)		      |	/* 00000058 00000298  B1 49 00 18 */	sth r10, 0x18(r9)
/* 00000058 00000098  91 69 00 20 */	stw r11, 0x20(r9)		      |	/* 0000005C 0000029C  4E 80 00 20 */	blr
/* 0000005C 0000009C  B0 09 00 18 */	sth r0, 0x18(r9)		      |	.endfn __Q214CCollisionPart9CPartInfo
/* 00000060 000000A0  4E 80 00 20 */	blr				      <
.endfn __ct__Q214CCollisionPart9CPartInfoFv				      <
									      <
# .text:0x64 | size: 0x9C						      <
# CCollisionPart::CCollisionPart(CCollisionPart::KindType)		      <
.fn __ct__14CCollisionPartFQ214CCollisionPart8KindType, global		      <
/* 00000064 000000A4  94 21 FF E8 */	stwu r1, -0x18(r1)		      <
/* 00000068 000000A8  7C 08 02 A6 */	mflr r0				      <
/* 0000006C 000000AC  BF A1 00 0C */	stmw r29, 0xc(r1)		      <
/* 00000070 000000B0  90 01 00 1C */	stw r0, 0x1c(r1)		      <
/* 00000074 000000B4  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string <
/* 00000078 000000B8  3D 20 00 00 */	lis r9, lbl_802B1040@ha		      <
/* 0000007C 000000BC  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string <
/* 00000080 000000C0  7C 7E 1B 78 */	mr r30, r3			      <
/* 00000084 000000C4  39 29 00 00 */	addi r9, r9, lbl_802B1040@l	      <
/* 00000088 000000C8  39 7E 00 04 */	addi r11, r30, 0x4		      <
/* 0000008C 000000CC  91 3E 00 34 */	stw r9, 0x34(r30)		      <
/* 00000090 000000D0  38 00 00 00 */	li r0, 0x0			      <
/* 00000094 000000D4  91 5E 00 28 */	stw r10, 0x28(r30)		      <
/* 00000098 000000D8  39 20 00 78 */	li r9, 0x78			      <
/* 0000009C 000000DC  98 0B 00 1C */	stb r0, 0x1c(r11)		      <
/* 000000A0 000000E0  3D 40 00 00 */	lis r10, lbl_8026E218@ha	      <
/* 000000A4 000000E4  99 2B 00 1D */	stb r9, 0x1d(r11)		      <
/* 000000A8 000000E8  39 1E 00 10 */	addi r8, r30, 0x10		      <
/* 000000AC 000000EC  38 00 FF FF */	li r0, -0x1			      <
/* 000000B0 000000F0  39 20 00 00 */	li r9, 0x0			      <
/* 000000B4 000000F4  C0 0A 00 00 */	lfs f0, lbl_8026E218@l(r10)	      <
/* 000000B8 000000F8  7C 9D 23 78 */	mr r29, r4			      <
/* 000000BC 000000FC  D0 0B 00 08 */	stfs f0, 0x8(r11)		      <
/* 000000C0 00000100  D0 0B 00 04 */	stfs f0, 0x4(r11)		      <
/* 000000C4 00000104  D0 1E 00 04 */	stfs f0, 0x4(r30)		      <
/* 000000C8 00000108  D0 08 00 04 */	stfs f0, 0x4(r8)		      <
/* 000000CC 0000010C  D0 08 00 08 */	stfs f0, 0x8(r8)		      <
/* 000000D0 00000110  D0 1E 00 10 */	stfs f0, 0x10(r30)		      <
/* 000000D4 00000114  91 2B 00 20 */	stw r9, 0x20(r11)		      <
/* 000000D8 00000118  B0 0B 00 1A */	sth r0, 0x1a(r11)		      <
/* 000000DC 0000011C  B0 0B 00 18 */	sth r0, 0x18(r11)		      <
/* 000000E0 00000120  48 00 00 01 */	bl Initialize__14CCollisionPartFv     <
/* 000000E4 00000124  9B BE 00 20 */	stb r29, 0x20(r30)		      <
/* 000000E8 00000128  7F C3 F3 78 */	mr r3, r30			      <
/* 000000EC 0000012C  80 01 00 1C */	lwz r0, 0x1c(r1)		      <
/* 000000F0 00000130  7C 08 03 A6 */	mtlr r0				      <
/* 000000F4 00000134  BB A1 00 0C */	lmw r29, 0xc(r1)		      <
/* 000000F8 00000138  38 21 00 18 */	addi r1, r1, 0x18		      <
/* 000000FC 0000013C  4E 80 00 20 */	blr				      <
.endfn __ct__14CCollisionPartFQ214CCollisionPart8KindType		      <

# .text:0x100 | size: 0x64						      |	# .text:0x60 | size: 0x6C
									      >	.fn __14CCollisionPartQ214CCollisionPart8KindType, global
									      >	/* 00000060 000002A0  94 21 FF F0 */	stwu r1, -0x10(r1)
									      >	/* 00000064 000002A4  7C 08 02 A6 */	mflr r0
									      >	/* 00000068 000002A8  BF C1 00 08 */	stmw r30, 0x8(r1)
									      >	/* 0000006C 000002AC  90 01 00 14 */	stw r0, 0x14(r1)
									      >	/* 00000070 000002B0  7C 7E 1B 78 */	mr r30, r3
									      >	/* 00000074 000002B4  3D 60 00 00 */	lis r11, .rodata+0x4@ha
									      >	/* 00000078 000002B8  98 9E 00 18 */	stb r4, 0x18(r30)
									      >	/* 0000007C 000002BC  3D 40 00 00 */	lis r10, m_EmptyData__Q25x_std6string
									      >	/* 00000080 000002C0  C0 0B 00 04 */	lfs f0, .rodata+0x4@l(r11)
									      >	/* 00000084 000002C4  3D 20 00 00 */	lis r9, _vt.14CCollisionPart@ha
									      >	/* 00000088 000002C8  80 0A 00 00 */	lwz r0, m_EmptyData__Q25x_std6string@
									      >	/* 0000008C 000002CC  39 29 00 00 */	addi r9, r9, _vt.14CCollisionPart@l
									      >	/* 00000090 000002D0  91 3E 00 28 */	stw r9, 0x28(r30)
									      >	/* 00000094 000002D4  D0 1E 00 14 */	stfs f0, 0x14(r30)
									      >	/* 00000098 000002D8  90 1E 00 1C */	stw r0, 0x1c(r30)
									      >	/* 0000009C 000002DC  D0 1E 00 00 */	stfs f0, 0x0(r30)
									      >	/* 000000A0 000002E0  D0 1E 00 04 */	stfs f0, 0x4(r30)
									      >	/* 000000A4 000002E4  D0 1E 00 08 */	stfs f0, 0x8(r30)
									      >	/* 000000A8 000002E8  D0 1E 00 0C */	stfs f0, 0xc(r30)
									      >	/* 000000AC 000002EC  D0 1E 00 10 */	stfs f0, 0x10(r30)
									      >	/* 000000B0 000002F0  48 00 00 01 */	bl Initialize__14CCollisionPartFv
									      >	/* 000000B4 000002F4  7F C3 F3 78 */	mr r3, r30
									      >	/* 000000B8 000002F8  80 01 00 14 */	lwz r0, 0x14(r1)
									      >	/* 000000BC 000002FC  7C 08 03 A6 */	mtlr r0
									      >	/* 000000C0 00000300  BB C1 00 08 */	lmw r30, 0x8(r1)
									      >	/* 000000C4 00000304  38 21 00 10 */	addi r1, r1, 0x10
									      >	/* 000000C8 00000308  4E 80 00 20 */	blr
									      >	.endfn __14CCollisionPartQ214CCollisionPart8KindType
									      >
									      >	# .text:0xCC | size: 0x58
.fn fn_80122740, global								.fn fn_80122740, global
/* 00000100 00000140  94 21 FF F0 */	stwu r1, -0x10(r1)		      |	/* 000000CC 0000030C  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000104 00000144  7C 08 02 A6 */	mflr r0				      |	/* 000000D0 00000310  7C 08 02 A6 */	mflr r0
/* 00000108 00000148  BF C1 00 08 */	stmw r30, 0x8(r1)		      |	/* 000000D4 00000314  BF C1 00 08 */	stmw r30, 0x8(r1)
/* 0000010C 0000014C  90 01 00 14 */	stw r0, 0x14(r1)		      |	/* 000000D8 00000318  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000110 00000150  7C 7F 1B 78 */	mr r31, r3			      |	/* 000000DC 0000031C  7C 7F 1B 78 */	mr r31, r3
/* 00000114 00000154  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 000000E0 00000320  3D 20 00 00 */	lis r9, m_EmptyData__Q25x_std6string@
/* 00000118 00000158  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 000000E4 00000324  81 69 00 00 */	lwz r11, m_EmptyData__Q25x_std6string
/* 0000011C 0000015C  3D 20 00 00 */	lis r9, lbl_802B1040@ha		      |	/* 000000E8 00000328  7C 9E 23 78 */	mr r30, r4
/* 00000120 00000160  80 1F 00 28 */	lwz r0, 0x28(r31)		      |	/* 000000EC 0000032C  80 1F 00 1C */	lwz r0, 0x1c(r31)
/* 00000124 00000164  39 29 00 00 */	addi r9, r9, lbl_802B1040@l	      |	/* 000000F0 00000330  7C 00 58 00 */	cmpw r0, r11
/* 00000128 00000168  38 7F 00 28 */	addi r3, r31, 0x28		      |	/* 000000F4 00000334  41 82 01 00 */	beq .text+0x100
/* 0000012C 0000016C  7C 9E 23 78 */	mr r30, r4			      |	/* 000000F8 00000338  38 7F 00 1C */	addi r3, r31, 0x1c
/* 00000130 00000170  7C 00 50 00 */	cmpw r0, r10			      |	/* 000000FC 0000033C  48 00 00 01 */	bl Delete__Q25x_std6stringFv
/* 00000134 00000174  91 3F 00 34 */	stw r9, 0x34(r31)		      |	/* 00000100 00000340  73 C0 00 01 */	andi. r0, r30, 0x1
/* 00000138 00000178  41 82 00 08 */	beq .L_00000140			      |	/* 00000104 00000344  41 82 01 10 */	beq .text+0x110
/* 0000013C 0000017C  48 00 00 01 */	bl Delete__Q25x_std6stringFv	      |	/* 00000108 00000348  7F E3 FB 78 */	mr r3, r31
.L_00000140:								      |	/* 0000010C 0000034C  48 00 00 01 */	bl __dl__19CGameClassAllocatorPv
/* 00000140 00000180  73 C0 00 01 */	andi. r0, r30, 0x1		      |	/* 00000110 00000350  80 01 00 14 */	lwz r0, 0x14(r1)
/* 00000144 00000184  41 82 00 0C */	beq .L_00000150			      |	/* 00000114 00000354  7C 08 03 A6 */	mtlr r0
/* 00000148 00000188  7F E3 FB 78 */	mr r3, r31			      |	/* 00000118 00000358  BB C1 00 08 */	lmw r30, 0x8(r1)
/* 0000014C 0000018C  48 00 00 01 */	bl __dl__19CGameClassAllocatorPv      |	/* 0000011C 0000035C  38 21 00 10 */	addi r1, r1, 0x10
.L_00000150:								      |	/* 00000120 00000360  4E 80 00 20 */	blr
/* 00000150 00000190  80 01 00 14 */	lwz r0, 0x14(r1)		      <
/* 00000154 00000194  7C 08 03 A6 */	mtlr r0				      <
/* 00000158 00000198  BB C1 00 08 */	lmw r30, 0x8(r1)		      <
/* 0000015C 0000019C  38 21 00 10 */	addi r1, r1, 0x10		      <
/* 00000160 000001A0  4E 80 00 20 */	blr				      <
.endfn fn_80122740								.endfn fn_80122740
									      >
									      >	# 0x00000000..0x00000008 | size: 0x8
									      >	.rodata
									      >	.balign 4
									      >		.4byte 0x00000000
									      >		.4byte 0x00000000

```

### collision_part_ctor_review_2

```text
.include "macros.inc"								.include "macros.inc"
.file "collision_part_ctor.cpp"						      |	.file "20261117_154602_383105_attempt2_compile0.cpp"

# 0x00000000..0x00000164 | size: 0x164					      |	# 0x00000000..0x000000E4 | size: 0xE4
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x8								# .text:0x0 | size: 0x8
.fn fn_80122640, global								.fn fn_80122640, global
/* 00000000 00000040  D0 23 00 2C */	stfs f1, 0x2c(r3)		      |	/* 00000000 00000230  D0 23 00 24 */	stfs f1, 0x24(r3)
/* 00000004 00000044  4E 80 00 20 */	blr				      |	/* 00000004 00000234  4E 80 00 20 */	blr
.endfn fn_80122640								.endfn fn_80122640

# .text:0x8 | size: 0x5C						      |	# .text:0x8 | size: 0x38
# CCollisionPart::CPartInfo::CPartInfo()				      |	.fn __Q214CCollisionPart9CPartInfo, global
.fn __ct__Q214CCollisionPart9CPartInfoFv, global			      |	/* 00000008 00000238  7C 69 1B 78 */	mr r9, r3
/* 00000008 00000048  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 0000000C 0000023C  38 00 00 00 */	li r0, 0x0
/* 0000000C 0000004C  7C 69 1B 78 */	mr r9, r3			      |	/* 00000010 00000240  39 60 00 78 */	li r11, 0x78
/* 00000010 00000050  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 00000014 00000244  98 09 00 1C */	stb r0, 0x1c(r9)
/* 00000014 00000054  38 00 00 00 */	li r0, 0x0			      |	/* 00000018 00000248  99 69 00 1D */	stb r11, 0x1d(r9)
/* 00000018 00000058  39 60 00 78 */	li r11, 0x78			      |	/* 0000001C 0000024C  3D 40 00 00 */	lis r10, m_EmptyData__Q25x_std6string
/* 0000001C 0000005C  98 09 00 1C */	stb r0, 0x1c(r9)		      |	/* 00000020 00000250  39 00 FF FF */	li r8, -0x1
/* 00000020 00000060  91 49 00 24 */	stw r10, 0x24(r9)		      |	/* 00000024 00000254  38 00 00 00 */	li r0, 0x0
/* 00000024 00000064  3D 00 00 00 */	lis r8, lbl_8026E214@ha		      |	/* 00000028 00000258  81 6A 00 00 */	lwz r11, m_EmptyData__Q25x_std6string
/* 00000028 00000068  99 69 00 1D */	stb r11, 0x1d(r9)		      |	/* 0000002C 0000025C  B1 09 00 1A */	sth r8, 0x1a(r9)
/* 0000002C 0000006C  39 49 00 0C */	addi r10, r9, 0xc		      |	/* 00000030 00000260  90 09 00 20 */	stw r0, 0x20(r9)
/* 00000030 00000070  38 00 FF FF */	li r0, -0x1			      |	/* 00000034 00000264  91 69 00 24 */	stw r11, 0x24(r9)
/* 00000034 00000074  39 60 00 00 */	li r11, 0x0			      |	/* 00000038 00000268  B1 09 00 18 */	sth r8, 0x18(r9)
/* 00000038 00000078  C0 08 00 00 */	lfs f0, lbl_8026E214@l(r8)	      |	/* 0000003C 0000026C  4E 80 00 20 */	blr
/* 0000003C 0000007C  D0 09 00 08 */	stfs f0, 0x8(r9)		      |	.endfn __Q214CCollisionPart9CPartInfo
/* 00000040 00000080  D0 09 00 04 */	stfs f0, 0x4(r9)		      <
/* 00000044 00000084  D0 09 00 00 */	stfs f0, 0x0(r9)		      <
/* 00000048 00000088  D0 0A 00 04 */	stfs f0, 0x4(r10)		      <
/* 0000004C 0000008C  D0 0A 00 08 */	stfs f0, 0x8(r10)		      <
/* 00000050 00000090  D0 09 00 0C */	stfs f0, 0xc(r9)		      <
/* 00000054 00000094  B0 09 00 1A */	sth r0, 0x1a(r9)		      <
/* 00000058 00000098  91 69 00 20 */	stw r11, 0x20(r9)		      <
/* 0000005C 0000009C  B0 09 00 18 */	sth r0, 0x18(r9)		      <
/* 00000060 000000A0  4E 80 00 20 */	blr				      <
.endfn __ct__Q214CCollisionPart9CPartInfoFv				      <

# .text:0x64 | size: 0x9C						      |	# .text:0x40 | size: 0x4C
# CCollisionPart::CCollisionPart(CCollisionPart::KindType)		      |	.fn __14CCollisionPartQ214CCollisionPart8KindType, global
.fn __ct__14CCollisionPartFQ214CCollisionPart8KindType, global		      |	/* 00000040 00000270  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000064 000000A4  94 21 FF E8 */	stwu r1, -0x18(r1)		      |	/* 00000044 00000274  7C 08 02 A6 */	mflr r0
/* 00000068 000000A8  7C 08 02 A6 */	mflr r0				      |	/* 00000048 00000278  BF C1 00 08 */	stmw r30, 0x8(r1)
/* 0000006C 000000AC  BF A1 00 0C */	stmw r29, 0xc(r1)		      |	/* 0000004C 0000027C  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000070 000000B0  90 01 00 1C */	stw r0, 0x1c(r1)		      |	/* 00000050 00000280  7C 7E 1B 78 */	mr r30, r3
/* 00000074 000000B4  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 00000054 00000284  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string
/* 00000078 000000B8  3D 20 00 00 */	lis r9, lbl_802B1040@ha		      |	/* 00000058 00000288  98 9E 00 1C */	stb r4, 0x1c(r30)
/* 0000007C 000000BC  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 0000005C 0000028C  3D 20 00 00 */	lis r9, _vt.14CCollisionPart@ha
/* 00000080 000000C0  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000060 00000290  39 29 00 00 */	addi r9, r9, _vt.14CCollisionPart@l
/* 00000084 000000C4  39 29 00 00 */	addi r9, r9, lbl_802B1040@l	      |	/* 00000064 00000294  80 0B 00 00 */	lwz r0, m_EmptyData__Q25x_std6string@
/* 00000088 000000C8  39 7E 00 04 */	addi r11, r30, 0x4		      |	/* 00000068 00000298  91 3E 00 28 */	stw r9, 0x28(r30)
/* 0000008C 000000CC  91 3E 00 34 */	stw r9, 0x34(r30)		      |	/* 0000006C 0000029C  90 1E 00 20 */	stw r0, 0x20(r30)
/* 00000090 000000D0  38 00 00 00 */	li r0, 0x0			      |	/* 00000070 000002A0  48 00 00 01 */	bl Initialize__14CCollisionPartFv
/* 00000094 000000D4  91 5E 00 28 */	stw r10, 0x28(r30)		      |	/* 00000074 000002A4  7F C3 F3 78 */	mr r3, r30
/* 00000098 000000D8  39 20 00 78 */	li r9, 0x78			      |	/* 00000078 000002A8  80 01 00 14 */	lwz r0, 0x14(r1)
/* 0000009C 000000DC  98 0B 00 1C */	stb r0, 0x1c(r11)		      |	/* 0000007C 000002AC  7C 08 03 A6 */	mtlr r0
/* 000000A0 000000E0  3D 40 00 00 */	lis r10, lbl_8026E218@ha	      |	/* 00000080 000002B0  BB C1 00 08 */	lmw r30, 0x8(r1)
/* 000000A4 000000E4  99 2B 00 1D */	stb r9, 0x1d(r11)		      |	/* 00000084 000002B4  38 21 00 10 */	addi r1, r1, 0x10
/* 000000A8 000000E8  39 1E 00 10 */	addi r8, r30, 0x10		      |	/* 00000088 000002B8  4E 80 00 20 */	blr
/* 000000AC 000000EC  38 00 FF FF */	li r0, -0x1			      |	.endfn __14CCollisionPartQ214CCollisionPart8KindType
/* 000000B0 000000F0  39 20 00 00 */	li r9, 0x0			      <
/* 000000B4 000000F4  C0 0A 00 00 */	lfs f0, lbl_8026E218@l(r10)	      <
/* 000000B8 000000F8  7C 9D 23 78 */	mr r29, r4			      <
/* 000000BC 000000FC  D0 0B 00 08 */	stfs f0, 0x8(r11)		      <
/* 000000C0 00000100  D0 0B 00 04 */	stfs f0, 0x4(r11)		      <
/* 000000C4 00000104  D0 1E 00 04 */	stfs f0, 0x4(r30)		      <
/* 000000C8 00000108  D0 08 00 04 */	stfs f0, 0x4(r8)		      <
/* 000000CC 0000010C  D0 08 00 08 */	stfs f0, 0x8(r8)		      <
/* 000000D0 00000110  D0 1E 00 10 */	stfs f0, 0x10(r30)		      <
/* 000000D4 00000114  91 2B 00 20 */	stw r9, 0x20(r11)		      <
/* 000000D8 00000118  B0 0B 00 1A */	sth r0, 0x1a(r11)		      <
/* 000000DC 0000011C  B0 0B 00 18 */	sth r0, 0x18(r11)		      <
/* 000000E0 00000120  48 00 00 01 */	bl Initialize__14CCollisionPartFv     <
/* 000000E4 00000124  9B BE 00 20 */	stb r29, 0x20(r30)		      <
/* 000000E8 00000128  7F C3 F3 78 */	mr r3, r30			      <
/* 000000EC 0000012C  80 01 00 1C */	lwz r0, 0x1c(r1)		      <
/* 000000F0 00000130  7C 08 03 A6 */	mtlr r0				      <
/* 000000F4 00000134  BB A1 00 0C */	lmw r29, 0xc(r1)		      <
/* 000000F8 00000138  38 21 00 18 */	addi r1, r1, 0x18		      <
/* 000000FC 0000013C  4E 80 00 20 */	blr				      <
.endfn __ct__14CCollisionPartFQ214CCollisionPart8KindType		      <

# .text:0x100 | size: 0x64						      |	# .text:0x8C | size: 0x58
.fn fn_80122740, global								.fn fn_80122740, global
/* 00000100 00000140  94 21 FF F0 */	stwu r1, -0x10(r1)		      |	/* 0000008C 000002BC  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000104 00000144  7C 08 02 A6 */	mflr r0				      |	/* 00000090 000002C0  7C 08 02 A6 */	mflr r0
/* 00000108 00000148  BF C1 00 08 */	stmw r30, 0x8(r1)		      |	/* 00000094 000002C4  BF C1 00 08 */	stmw r30, 0x8(r1)
/* 0000010C 0000014C  90 01 00 14 */	stw r0, 0x14(r1)		      |	/* 00000098 000002C8  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000110 00000150  7C 7F 1B 78 */	mr r31, r3			      |	/* 0000009C 000002CC  7C 7F 1B 78 */	mr r31, r3
/* 00000114 00000154  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 000000A0 000002D0  3D 20 00 00 */	lis r9, m_EmptyData__Q25x_std6string@
/* 00000118 00000158  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 000000A4 000002D4  81 69 00 00 */	lwz r11, m_EmptyData__Q25x_std6string
/* 0000011C 0000015C  3D 20 00 00 */	lis r9, lbl_802B1040@ha		      |	/* 000000A8 000002D8  7C 9E 23 78 */	mr r30, r4
/* 00000120 00000160  80 1F 00 28 */	lwz r0, 0x28(r31)		      |	/* 000000AC 000002DC  80 1F 00 20 */	lwz r0, 0x20(r31)
/* 00000124 00000164  39 29 00 00 */	addi r9, r9, lbl_802B1040@l	      |	/* 000000B0 000002E0  7C 00 58 00 */	cmpw r0, r11
/* 00000128 00000168  38 7F 00 28 */	addi r3, r31, 0x28		      |	/* 000000B4 000002E4  41 82 00 C0 */	beq .text+0xC0
/* 0000012C 0000016C  7C 9E 23 78 */	mr r30, r4			      |	/* 000000B8 000002E8  38 7F 00 20 */	addi r3, r31, 0x20
/* 00000130 00000170  7C 00 50 00 */	cmpw r0, r10			      |	/* 000000BC 000002EC  48 00 00 01 */	bl Delete__Q25x_std6stringFv
/* 00000134 00000174  91 3F 00 34 */	stw r9, 0x34(r31)		      |	/* 000000C0 000002F0  73 C0 00 01 */	andi. r0, r30, 0x1
/* 00000138 00000178  41 82 00 08 */	beq .L_00000140			      |	/* 000000C4 000002F4  41 82 00 D0 */	beq .text+0xD0
/* 0000013C 0000017C  48 00 00 01 */	bl Delete__Q25x_std6stringFv	      |	/* 000000C8 000002F8  7F E3 FB 78 */	mr r3, r31
.L_00000140:								      |	/* 000000CC 000002FC  48 00 00 01 */	bl __dl__19CGameClassAllocatorPv
/* 00000140 00000180  73 C0 00 01 */	andi. r0, r30, 0x1		      |	/* 000000D0 00000300  80 01 00 14 */	lwz r0, 0x14(r1)
/* 00000144 00000184  41 82 00 0C */	beq .L_00000150			      |	/* 000000D4 00000304  7C 08 03 A6 */	mtlr r0
/* 00000148 00000188  7F E3 FB 78 */	mr r3, r31			      |	/* 000000D8 00000308  BB C1 00 08 */	lmw r30, 0x8(r1)
/* 0000014C 0000018C  48 00 00 01 */	bl __dl__19CGameClassAllocatorPv      |	/* 000000DC 0000030C  38 21 00 10 */	addi r1, r1, 0x10
.L_00000150:								      |	/* 000000E0 00000310  4E 80 00 20 */	blr
/* 00000150 00000190  80 01 00 14 */	lwz r0, 0x14(r1)		      <
/* 00000154 00000194  7C 08 03 A6 */	mtlr r0				      <
/* 00000158 00000198  BB C1 00 08 */	lmw r30, 0x8(r1)		      <
/* 0000015C 0000019C  38 21 00 10 */	addi r1, r1, 0x10		      <
/* 00000160 000001A0  4E 80 00 20 */	blr				      <
.endfn fn_80122740								.endfn fn_80122740

```

### collision_part_ctor_bounds_only

```text
.include "macros.inc"								.include "macros.inc"
.file "collision_part_ctor.cpp"						      |	.file "collision_part_ctor_bounds_only.cpp"

# 0x00000000..0x00000164 | size: 0x164					      |	# 0x00000000..0x00000104 | size: 0x104
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x8								# .text:0x0 | size: 0x8
.fn fn_80122640, global								.fn fn_80122640, global
/* 00000000 00000040  D0 23 00 2C */	stfs f1, 0x2c(r3)		      |	/* 00000000 00000238  D0 23 00 20 */	stfs f1, 0x20(r3)
/* 00000004 00000044  4E 80 00 20 */	blr				      |	/* 00000004 0000023C  4E 80 00 20 */	blr
.endfn fn_80122640								.endfn fn_80122640

# .text:0x8 | size: 0x5C						      |	# .text:0x8 | size: 0x58
# CCollisionPart::CPartInfo::CPartInfo()				      |	.fn __Q214CCollisionPart9CPartInfo, global
.fn __ct__Q214CCollisionPart9CPartInfoFv, global			      |	/* 00000008 00000240  7C 69 1B 78 */	mr r9, r3
/* 00000008 00000048  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 0000000C 00000244  38 00 00 00 */	li r0, 0x0
/* 0000000C 0000004C  7C 69 1B 78 */	mr r9, r3			      |	/* 00000010 00000248  39 60 00 78 */	li r11, 0x78
/* 00000010 00000050  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 00000014 0000024C  98 09 00 1C */	stb r0, 0x1c(r9)
/* 00000014 00000054  38 00 00 00 */	li r0, 0x0			      |	/* 00000018 00000250  99 69 00 1D */	stb r11, 0x1d(r9)
/* 00000018 00000058  39 60 00 78 */	li r11, 0x78			      |	/* 0000001C 00000254  3D 40 00 00 */	lis r10, .rodata@ha
/* 0000001C 0000005C  98 09 00 1C */	stb r0, 0x1c(r9)		      |	/* 00000020 00000258  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string
/* 00000020 00000060  91 49 00 24 */	stw r10, 0x24(r9)		      |	/* 00000024 0000025C  C0 0A 00 00 */	lfs f0, .rodata@l(r10)
/* 00000024 00000064  3D 00 00 00 */	lis r8, lbl_8026E214@ha		      |	/* 00000028 00000260  81 0B 00 00 */	lwz r8, m_EmptyData__Q25x_std6string@
/* 00000028 00000068  99 69 00 1D */	stb r11, 0x1d(r9)		      |	/* 0000002C 00000264  39 40 FF FF */	li r10, -0x1
/* 0000002C 0000006C  39 49 00 0C */	addi r10, r9, 0xc		      |	/* 00000030 00000268  38 00 00 00 */	li r0, 0x0
/* 00000030 00000070  38 00 FF FF */	li r0, -0x1			      |	/* 00000034 0000026C  D0 09 00 14 */	stfs f0, 0x14(r9)
/* 00000034 00000074  39 60 00 00 */	li r11, 0x0			      |	/* 00000038 00000270  B1 49 00 1A */	sth r10, 0x1a(r9)
/* 00000038 00000078  C0 08 00 00 */	lfs f0, lbl_8026E214@l(r8)	      |	/* 0000003C 00000274  90 09 00 20 */	stw r0, 0x20(r9)
/* 0000003C 0000007C  D0 09 00 08 */	stfs f0, 0x8(r9)		      |	/* 00000040 00000278  91 09 00 24 */	stw r8, 0x24(r9)
/* 00000040 00000080  D0 09 00 04 */	stfs f0, 0x4(r9)		      |	/* 00000044 0000027C  D0 09 00 00 */	stfs f0, 0x0(r9)
/* 00000044 00000084  D0 09 00 00 */	stfs f0, 0x0(r9)		      |	/* 00000048 00000280  D0 09 00 04 */	stfs f0, 0x4(r9)
/* 00000048 00000088  D0 0A 00 04 */	stfs f0, 0x4(r10)		      |	/* 0000004C 00000284  D0 09 00 08 */	stfs f0, 0x8(r9)
/* 0000004C 0000008C  D0 0A 00 08 */	stfs f0, 0x8(r10)		      |	/* 00000050 00000288  D0 09 00 0C */	stfs f0, 0xc(r9)
/* 00000050 00000090  D0 09 00 0C */	stfs f0, 0xc(r9)		      |	/* 00000054 0000028C  D0 09 00 10 */	stfs f0, 0x10(r9)
/* 00000054 00000094  B0 09 00 1A */	sth r0, 0x1a(r9)		      |	/* 00000058 00000290  B1 49 00 18 */	sth r10, 0x18(r9)
/* 00000058 00000098  91 69 00 20 */	stw r11, 0x20(r9)		      |	/* 0000005C 00000294  4E 80 00 20 */	blr
/* 0000005C 0000009C  B0 09 00 18 */	sth r0, 0x18(r9)		      |	.endfn __Q214CCollisionPart9CPartInfo
/* 00000060 000000A0  4E 80 00 20 */	blr				      <
.endfn __ct__Q214CCollisionPart9CPartInfoFv				      <
									      <
# .text:0x64 | size: 0x9C						      <
# CCollisionPart::CCollisionPart(CCollisionPart::KindType)		      <
.fn __ct__14CCollisionPartFQ214CCollisionPart8KindType, global		      <
/* 00000064 000000A4  94 21 FF E8 */	stwu r1, -0x18(r1)		      <
/* 00000068 000000A8  7C 08 02 A6 */	mflr r0				      <
/* 0000006C 000000AC  BF A1 00 0C */	stmw r29, 0xc(r1)		      <
/* 00000070 000000B0  90 01 00 1C */	stw r0, 0x1c(r1)		      <
/* 00000074 000000B4  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string <
/* 00000078 000000B8  3D 20 00 00 */	lis r9, lbl_802B1040@ha		      <
/* 0000007C 000000BC  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string <
/* 00000080 000000C0  7C 7E 1B 78 */	mr r30, r3			      <
/* 00000084 000000C4  39 29 00 00 */	addi r9, r9, lbl_802B1040@l	      <
/* 00000088 000000C8  39 7E 00 04 */	addi r11, r30, 0x4		      <
/* 0000008C 000000CC  91 3E 00 34 */	stw r9, 0x34(r30)		      <
/* 00000090 000000D0  38 00 00 00 */	li r0, 0x0			      <
/* 00000094 000000D4  91 5E 00 28 */	stw r10, 0x28(r30)		      <
/* 00000098 000000D8  39 20 00 78 */	li r9, 0x78			      <
/* 0000009C 000000DC  98 0B 00 1C */	stb r0, 0x1c(r11)		      <
/* 000000A0 000000E0  3D 40 00 00 */	lis r10, lbl_8026E218@ha	      <
/* 000000A4 000000E4  99 2B 00 1D */	stb r9, 0x1d(r11)		      <
/* 000000A8 000000E8  39 1E 00 10 */	addi r8, r30, 0x10		      <
/* 000000AC 000000EC  38 00 FF FF */	li r0, -0x1			      <
/* 000000B0 000000F0  39 20 00 00 */	li r9, 0x0			      <
/* 000000B4 000000F4  C0 0A 00 00 */	lfs f0, lbl_8026E218@l(r10)	      <
/* 000000B8 000000F8  7C 9D 23 78 */	mr r29, r4			      <
/* 000000BC 000000FC  D0 0B 00 08 */	stfs f0, 0x8(r11)		      <
/* 000000C0 00000100  D0 0B 00 04 */	stfs f0, 0x4(r11)		      <
/* 000000C4 00000104  D0 1E 00 04 */	stfs f0, 0x4(r30)		      <
/* 000000C8 00000108  D0 08 00 04 */	stfs f0, 0x4(r8)		      <
/* 000000CC 0000010C  D0 08 00 08 */	stfs f0, 0x8(r8)		      <
/* 000000D0 00000110  D0 1E 00 10 */	stfs f0, 0x10(r30)		      <
/* 000000D4 00000114  91 2B 00 20 */	stw r9, 0x20(r11)		      <
/* 000000D8 00000118  B0 0B 00 1A */	sth r0, 0x1a(r11)		      <
/* 000000DC 0000011C  B0 0B 00 18 */	sth r0, 0x18(r11)		      <
/* 000000E0 00000120  48 00 00 01 */	bl Initialize__14CCollisionPartFv     <
/* 000000E4 00000124  9B BE 00 20 */	stb r29, 0x20(r30)		      <
/* 000000E8 00000128  7F C3 F3 78 */	mr r3, r30			      <
/* 000000EC 0000012C  80 01 00 1C */	lwz r0, 0x1c(r1)		      <
/* 000000F0 00000130  7C 08 03 A6 */	mtlr r0				      <
/* 000000F4 00000134  BB A1 00 0C */	lmw r29, 0xc(r1)		      <
/* 000000F8 00000138  38 21 00 18 */	addi r1, r1, 0x18		      <
/* 000000FC 0000013C  4E 80 00 20 */	blr				      <
.endfn __ct__14CCollisionPartFQ214CCollisionPart8KindType		      <

# .text:0x100 | size: 0x64						      |	# .text:0x60 | size: 0x4C
									      >	.fn __14CCollisionPartQ214CCollisionPart8KindType, global
									      >	/* 00000060 00000298  94 21 FF F0 */	stwu r1, -0x10(r1)
									      >	/* 00000064 0000029C  7C 08 02 A6 */	mflr r0
									      >	/* 00000068 000002A0  BF C1 00 08 */	stmw r30, 0x8(r1)
									      >	/* 0000006C 000002A4  90 01 00 14 */	stw r0, 0x14(r1)
									      >	/* 00000070 000002A8  7C 7E 1B 78 */	mr r30, r3
									      >	/* 00000074 000002AC  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string
									      >	/* 00000078 000002B0  98 9E 00 18 */	stb r4, 0x18(r30)
									      >	/* 0000007C 000002B4  3D 20 00 00 */	lis r9, _vt.14CCollisionPart@ha
									      >	/* 00000080 000002B8  39 29 00 00 */	addi r9, r9, _vt.14CCollisionPart@l
									      >	/* 00000084 000002BC  80 0B 00 00 */	lwz r0, m_EmptyData__Q25x_std6string@
									      >	/* 00000088 000002C0  91 3E 00 28 */	stw r9, 0x28(r30)
									      >	/* 0000008C 000002C4  90 1E 00 1C */	stw r0, 0x1c(r30)
									      >	/* 00000090 000002C8  48 00 00 01 */	bl Initialize__14CCollisionPartFv
									      >	/* 00000094 000002CC  7F C3 F3 78 */	mr r3, r30
									      >	/* 00000098 000002D0  80 01 00 14 */	lwz r0, 0x14(r1)
									      >	/* 0000009C 000002D4  7C 08 03 A6 */	mtlr r0
									      >	/* 000000A0 000002D8  BB C1 00 08 */	lmw r30, 0x8(r1)
									      >	/* 000000A4 000002DC  38 21 00 10 */	addi r1, r1, 0x10
									      >	/* 000000A8 000002E0  4E 80 00 20 */	blr
									      >	.endfn __14CCollisionPartQ214CCollisionPart8KindType
									      >
									      >	# .text:0xAC | size: 0x58
.fn fn_80122740, global								.fn fn_80122740, global
/* 00000100 00000140  94 21 FF F0 */	stwu r1, -0x10(r1)		      |	/* 000000AC 000002E4  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000104 00000144  7C 08 02 A6 */	mflr r0				      |	/* 000000B0 000002E8  7C 08 02 A6 */	mflr r0
/* 00000108 00000148  BF C1 00 08 */	stmw r30, 0x8(r1)		      |	/* 000000B4 000002EC  BF C1 00 08 */	stmw r30, 0x8(r1)
/* 0000010C 0000014C  90 01 00 14 */	stw r0, 0x14(r1)		      |	/* 000000B8 000002F0  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000110 00000150  7C 7F 1B 78 */	mr r31, r3			      |	/* 000000BC 000002F4  7C 7F 1B 78 */	mr r31, r3
/* 00000114 00000154  3D 60 00 00 */	lis r11, m_EmptyData__Q25x_std6string |	/* 000000C0 000002F8  3D 20 00 00 */	lis r9, m_EmptyData__Q25x_std6string@
/* 00000118 00000158  81 4B 00 00 */	lwz r10, m_EmptyData__Q25x_std6string |	/* 000000C4 000002FC  81 69 00 00 */	lwz r11, m_EmptyData__Q25x_std6string
/* 0000011C 0000015C  3D 20 00 00 */	lis r9, lbl_802B1040@ha		      |	/* 000000C8 00000300  7C 9E 23 78 */	mr r30, r4
/* 00000120 00000160  80 1F 00 28 */	lwz r0, 0x28(r31)		      |	/* 000000CC 00000304  80 1F 00 1C */	lwz r0, 0x1c(r31)
/* 00000124 00000164  39 29 00 00 */	addi r9, r9, lbl_802B1040@l	      |	/* 000000D0 00000308  7C 00 58 00 */	cmpw r0, r11
/* 00000128 00000168  38 7F 00 28 */	addi r3, r31, 0x28		      |	/* 000000D4 0000030C  41 82 00 E0 */	beq .text+0xE0
/* 0000012C 0000016C  7C 9E 23 78 */	mr r30, r4			      |	/* 000000D8 00000310  38 7F 00 1C */	addi r3, r31, 0x1c
/* 00000130 00000170  7C 00 50 00 */	cmpw r0, r10			      |	/* 000000DC 00000314  48 00 00 01 */	bl Delete__Q25x_std6stringFv
/* 00000134 00000174  91 3F 00 34 */	stw r9, 0x34(r31)		      |	/* 000000E0 00000318  73 C0 00 01 */	andi. r0, r30, 0x1
/* 00000138 00000178  41 82 00 08 */	beq .L_00000140			      |	/* 000000E4 0000031C  41 82 00 F0 */	beq .text+0xF0
/* 0000013C 0000017C  48 00 00 01 */	bl Delete__Q25x_std6stringFv	      |	/* 000000E8 00000320  7F E3 FB 78 */	mr r3, r31
.L_00000140:								      |	/* 000000EC 00000324  48 00 00 01 */	bl __dl__19CGameClassAllocatorPv
/* 00000140 00000180  73 C0 00 01 */	andi. r0, r30, 0x1		      |	/* 000000F0 00000328  80 01 00 14 */	lwz r0, 0x14(r1)
/* 00000144 00000184  41 82 00 0C */	beq .L_00000150			      |	/* 000000F4 0000032C  7C 08 03 A6 */	mtlr r0
/* 00000148 00000188  7F E3 FB 78 */	mr r3, r31			      |	/* 000000F8 00000330  BB C1 00 08 */	lmw r30, 0x8(r1)
/* 0000014C 0000018C  48 00 00 01 */	bl __dl__19CGameClassAllocatorPv      |	/* 000000FC 00000334  38 21 00 10 */	addi r1, r1, 0x10
.L_00000150:								      |	/* 00000100 00000338  4E 80 00 20 */	blr
/* 00000150 00000190  80 01 00 14 */	lwz r0, 0x14(r1)		      <
/* 00000154 00000194  7C 08 03 A6 */	mtlr r0				      <
/* 00000158 00000198  BB C1 00 08 */	lmw r30, 0x8(r1)		      <
/* 0000015C 0000019C  38 21 00 10 */	addi r1, r1, 0x10		      <
/* 00000160 000001A0  4E 80 00 20 */	blr				      <
.endfn fn_80122740								.endfn fn_80122740
									      >
									      >	# 0x00000000..0x00000004 | size: 0x4
									      >	.rodata
									      >	.balign 4
									      >		.4byte 0x00000000

```

