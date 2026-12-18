# Strict relocation verification and liveness experiment — 2026-11-17

## Promoted units

`fn_801a02d0` and `fn_80161d70` are Matching. The owned `.rodata` ranges are 0x8027DC00–0x8027DC08 and 0x80276530–0x80276538. The ordinary strict verifier returns 48/48 and 70/70, respectively; asmcheck reports zero assembly instructions; `main.dol` matches SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`; the build report and progress dashboard were regenerated. Both are listed in the automated promotion list.

The verifier accepts a retail named `.rodata` object against a candidate `.rodata` section reference only when the retail symbol is defined as a nonempty object in the target section, the section-relative offsets agree, the entire nonempty `.rodata` section contents agree, and relocation types and positions match. Strict mode remains the default. The real candidate objects with incorrect bytes `0000000080000000` remain rejected; wrong offsets and unknown names were also rejected. This object-level comparison does not independently prove linked placement: the SHA-1 gate checks the complete linked DOL.

Removing the two names from `symbols.txt` in the isolated experiment did not fix strict verification: DTK still generated named relocation targets. No symbol definitions were removed in production.

## Compiler path

`ninja -t commands build/GJXP51/src/game/fn_801a02d0.o` uses `tools/wibo .../ngccc.exe` with ProDG flags. `tools/wibo` can route to a native v1.79 build when present; in this checkout its `3.9.3-v1.79/cc1plus` path is absent, so the original executable runs through wibo. The agent had explicitly selected `3.9.3-v1.79-off` through `ngccc.py`; its object contained the wrong high word of the int-to-double constant. The machine-level cause is not proven. `evaluate()` now uses the same wrapper/driver and compiler options as Ninja, excluding dependency-file generation. The canonical agent output passes strict verification for both promoted units.

## `fn_8019a1c0` proposed liveness change

The provided combined declaration ordering, `obj = vtable; obj = obj2;`, bool and inline adjusted-this variant was compiled with the canonical path in `/tmp`. It scored 51/56, unchanged from the baseline; no production source was changed. The store to `obj` is overwritten before use in the supplied C++, so the result does not establish the claimed register liveness. Remaining emitted instructions have the same r11/r0 and r7/r9 discrepancies:

```diff
--- /home/lester/Documents/ChatGPT/REA/Vexx-Decomp/src/game/fn_8019a1c0.cpp	2026-11-14 20:39:29.464273958 -0600
+++ /tmp/fn_8019a1c0_vtable_live.cpp	2026-11-17 14:22:51.673826335 -0600
@@ -23,11 +23,11 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            bool isNull = obj2 == 0;
+            obj = vtable;
             obj = obj2;
-            void* adjThis = static_cast<char*>(player) + thisOffset;
+            void* adjThis = static_cast<char*>(player) + *reinterpret_cast<short*>(descriptor);
             if (!isNull) {
                 a = *reinterpret_cast<int*>(obj + 4);
             }
```

Full retail/candidate assembly diff from this experiment:

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019a1c0.cpp"							      |	.file "fn_8019a1c0_vtable_live.cpp"

# 0x00000000..0x000000E0 | size: 0xE0						# 0x00000000..0x000000E0 | size: 0xE0
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0xE0							# .text:0x0 | size: 0xE0
.fn fn_8019A1C0, global								.fn fn_8019A1C0, global
/* 00000000 00000040  94 21 FF D8 */	stwu r1, -0x28(r1)		      |	/* 00000000 00000118  94 21 FF D8 */	stwu r1, -0x28(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 0000011C  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 18 */	stmw r28, 0x18(r1)		      |	/* 00000008 00000120  BF 81 00 18 */	stmw r28, 0x18(r1)
/* 0000000C 0000004C  90 01 00 2C */	stw r0, 0x2c(r1)		      |	/* 0000000C 00000124  90 01 00 2C */	stw r0, 0x2c(r1)
/* 00000010 00000050  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000010 00000128  7C 7E 1B 78 */	mr r30, r3
/* 00000014 00000054  38 80 00 00 */	li r4, 0x0			      |	/* 00000014 0000012C  38 80 00 00 */	li r4, 0x0
/* 00000018 00000058  80 7E 00 58 */	lwz r3, 0x58(r30)		      |	/* 00000018 00000130  80 7E 00 58 */	lwz r3, 0x58(r30)
/* 0000001C 0000005C  3B 80 00 00 */	li r28, 0x0			      |	/* 0000001C 00000134  3B 80 00 00 */	li r28, 0x0
/* 00000020 00000060  48 00 00 01 */	bl Player__6CLevelCFi		      |	/* 00000020 00000138  48 00 00 01 */	bl Player__6CLevelCFi
/* 00000024 00000064  7C 7F 1B 79 */	mr. r31, r3			      |	/* 00000024 0000013C  7C 7F 1B 79 */	mr. r31, r3
/* 00000028 00000068  41 82 00 A0 */	beq .L_000000C8			      |	/* 00000028 00000140  41 82 00 C8 */	beq .text+0xC8
/* 0000002C 0000006C  81 3E 01 44 */	lwz r9, 0x144(r30)		      |	/* 0000002C 00000144  81 3E 01 44 */	lwz r9, 0x144(r30)
/* 00000030 00000070  38 80 00 00 */	li r4, 0x0			      |	/* 00000030 00000148  38 80 00 00 */	li r4, 0x0
/* 00000034 00000074  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 00000034 0000014C  2C 09 00 00 */	cmpwi r9, 0x0
/* 00000038 00000078  41 82 00 08 */	beq .L_00000040			      |	/* 00000038 00000150  41 82 00 40 */	beq .L_00000078
/* 0000003C 0000007C  80 89 00 00 */	lwz r4, 0x0(r9)			      |	/* 0000003C 00000154  80 89 00 00 */	lwz r4, 0x0(r9)
.L_00000040:								      |	/* 00000040 00000158  7F E3 FB 78 */	mr r3, r31
/* 00000040 00000080  7F E3 FB 78 */	mr r3, r31			      |	/* 00000044 0000015C  48 00 00 01 */	bl fn_800D00AC
/* 00000044 00000084  48 00 00 01 */	bl fn_800D00AC			      |	/* 00000048 00000160  7C 7D 1B 79 */	mr. r29, r3
/* 00000048 00000088  7C 7D 1B 79 */	mr. r29, r3			      |	/* 0000004C 00000164  41 82 00 C8 */	beq .text+0xC8
/* 0000004C 0000008C  41 82 00 7C */	beq .L_000000C8			      |	/* 00000050 00000168  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000050 00000090  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 00000054 0000016C  38 80 00 00 */	li r4, 0x0
/* 00000054 00000094  38 80 00 00 */	li r4, 0x0			      |	/* 00000058 00000170  81 5E 01 44 */	lwz r10, 0x144(r30)
/* 00000058 00000098  81 5E 01 44 */	lwz r10, 0x144(r30)		      |	/* 0000005C 00000174  A8 09 02 88 */	lha r0, 0x288(r9)
/* 0000005C 0000009C  A9 69 02 88 */	lha r11, 0x288(r9)		      |	/* 00000060 00000178  39 09 02 88 */	addi r8, r9, 0x288
/* 00000060 000000A0  39 09 02 88 */	addi r8, r9, 0x288		      |	/* 00000064 0000017C  21 2A 00 00 */	subfic r9, r10, 0x0
/* 00000064 000000A4  20 EA 00 00 */	subfic r7, r10, 0x0		      |	/* 00000068 00000180  7D 69 51 14 */	adde r11, r9, r10
/* 00000068 000000A8  7C 07 51 14 */	adde r0, r7, r10		      |	/* 0000006C 00000184  7D 49 53 78 */	mr r9, r10
/* 0000006C 000000AC  7D 49 53 78 */	mr r9, r10			      |	/* 00000070 00000188  7C 7F 02 14 */	add r3, r31, r0
/* 00000070 000000B0  7C 7F 5A 14 */	add r3, r31, r11		      |	/* 00000074 0000018C  2C 0B 00 00 */	cmpwi r11, 0x0
/* 00000074 000000B4  2C 00 00 00 */	cmpwi r0, 0x0			      |	.L_00000078:
/* 00000078 000000B8  40 82 00 08 */	bne .L_00000080			      |	/* 00000078 00000190  40 82 00 80 */	bne .text+0x80
/* 0000007C 000000BC  80 89 00 04 */	lwz r4, 0x4(r9)			      |	/* 0000007C 00000194  80 89 00 04 */	lwz r4, 0x4(r9)
.L_00000080:								      |	/* 00000080 00000198  38 A0 00 00 */	li r5, 0x0
/* 00000080 000000C0  38 A0 00 00 */	li r5, 0x0			      |	/* 00000084 0000019C  40 82 00 8C */	bne .text+0x8C
/* 00000084 000000C4  40 82 00 08 */	bne .L_0000008C			      |	/* 00000088 000001A0  80 AA 00 00 */	lwz r5, 0x0(r10)
/* 00000088 000000C8  80 AA 00 00 */	lwz r5, 0x0(r10)		      |	/* 0000008C 000001A4  80 08 00 04 */	lwz r0, 0x4(r8)
.L_0000008C:								      |	/* 00000090 000001A8  38 C1 00 08 */	addi r6, r1, 0x8
/* 0000008C 000000CC  80 08 00 04 */	lwz r0, 0x4(r8)			      |	/* 00000094 000001AC  38 E1 00 0C */	addi r7, r1, 0xc
/* 00000090 000000D0  38 C1 00 08 */	addi r6, r1, 0x8		      |	/* 00000098 000001B0  39 01 00 10 */	addi r8, r1, 0x10
/* 00000094 000000D4  38 E1 00 0C */	addi r7, r1, 0xc		      |	/* 0000009C 000001B4  39 21 00 14 */	addi r9, r1, 0x14
/* 00000098 000000D8  39 01 00 10 */	addi r8, r1, 0x10		      |	/* 000000A0 000001B8  7C 08 03 A6 */	mtlr r0
/* 0000009C 000000DC  39 21 00 14 */	addi r9, r1, 0x14		      |	/* 000000A4 000001BC  3B 80 00 01 */	li r28, 0x1
/* 000000A0 000000E0  7C 08 03 A6 */	mtlr r0				      |	/* 000000A8 000001C0  4E 80 00 21 */	blrl
/* 000000A4 000000E4  3B 80 00 01 */	li r28, 0x1			      |	/* 000000AC 000001C4  80 A1 00 08 */	lwz r5, 0x8(r1)
/* 000000A8 000000E8  4E 80 00 21 */	blrl				      |	/* 000000B0 000001C8  7F C3 F3 78 */	mr r3, r30
/* 000000AC 000000EC  80 A1 00 08 */	lwz r5, 0x8(r1)			      |	/* 000000B4 000001CC  C0 21 00 0C */	lfs f1, 0xc(r1)
/* 000000B0 000000F0  7F C3 F3 78 */	mr r3, r30			      |	/* 000000B8 000001D0  7F A4 EB 78 */	mr r4, r29
/* 000000B4 000000F4  C0 21 00 0C */	lfs f1, 0xc(r1)			      |	/* 000000BC 000001D4  80 C1 00 10 */	lwz r6, 0x10(r1)
/* 000000B8 000000F8  7F A4 EB 78 */	mr r4, r29			      |	/* 000000C0 000001D8  80 E1 00 14 */	lwz r7, 0x14(r1)
/* 000000BC 000000FC  80 C1 00 10 */	lwz r6, 0x10(r1)		      |	/* 000000C4 000001DC  48 00 00 01 */	bl fn_800D5830
/* 000000C0 00000100  80 E1 00 14 */	lwz r7, 0x14(r1)		      |	/* 000000C8 000001E0  7F 83 E3 78 */	mr r3, r28
/* 000000C4 00000104  48 00 00 01 */	bl fn_800D5830			      |	/* 000000CC 000001E4  80 01 00 2C */	lwz r0, 0x2c(r1)
.L_000000C8:								      |	/* 000000D0 000001E8  7C 08 03 A6 */	mtlr r0
/* 000000C8 00000108  7F 83 E3 78 */	mr r3, r28			      |	/* 000000D4 000001EC  BB 81 00 18 */	lmw r28, 0x18(r1)
/* 000000CC 0000010C  80 01 00 2C */	lwz r0, 0x2c(r1)		      |	/* 000000D8 000001F0  38 21 00 28 */	addi r1, r1, 0x28
/* 000000D0 00000110  7C 08 03 A6 */	mtlr r0				      |	/* 000000DC 000001F4  4E 80 00 20 */	blr
/* 000000D4 00000114  BB 81 00 18 */	lmw r28, 0x18(r1)		      <
/* 000000D8 00000118  38 21 00 28 */	addi r1, r1, 0x28		      <
/* 000000DC 0000011C  4E 80 00 20 */	blr				      <
.endfn fn_8019A1C0								.endfn fn_8019A1C0

```
