# fn_801ad12c focused continuation — 2026-11-19

This investigation was superseded by the 66/66 promotion documented in [fn_801ad12c-matching-2026-11-19.md](fn_801ad12c-matching-2026-11-19.md). The earlier production baseline was NonMatching at 260/264 bytes. The restored-copy candidate reaches 264 bytes and scores 55/66 without padding, or 57/66 with padding. These scores include unnormalized helper symbol names. The padding restores frame size but shifts iterator slots. The restored list copy is scheduled before the begin call. No candidate passed strict verification.

## Candidate source diff

```diff
--- production
+++ restored-copy
@@ -21,14 +21,15 @@
 
 extern "C" float fn_801AD12C(char* self)
 {
+    volatile char framePadding[8];
     void* list = self + 0x2F8;
     float result = lbl_802810B8;
 
-    void* endList = list;
+    void* endList = 0;
     if (list_size_safe(list) > 0)
     {
         MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        endList = list;
 
         for (;;)
         {
@@ -49,6 +50,7 @@
                 v = -v;
             result = (result >= v) ? result : v;
 
+            list = info;
             it.node = *static_cast<void**>(it.node);
         }
     }
```

## Candidate assembly diff

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_801ad12c.cpp"							      |	.file "restored-copy.cpp"

# 0x00000000..0x00000108 | size: 0x108						# 0x00000000..0x00000108 | size: 0x108
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x108							# .text:0x0 | size: 0x108
.fn fn_801AD12C, global								.fn fn_801AD12C, global
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 00000140  94 21 FF D0 */	stwu r1, -0x30(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000144  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 00000008 00000148  DB E1 00 28 */	stfd f31, 0x28(r1)
/* 0000000C 0000004C  BF A1 00 1C */	stmw r29, 0x1c(r1)		      |	/* 0000000C 0000014C  BF A1 00 1C */	stmw r29, 0x1c(r1)
/* 00000010 00000050  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000010 00000150  90 01 00 34 */	stw r0, 0x34(r1)
/* 00000014 00000054  3D 20 00 00 */	lis r9, lbl_802810B8@ha		      |	/* 00000014 00000154  3D 20 00 00 */	lis r9, lbl_802810B8@ha
/* 00000018 00000058  3B E3 02 F8 */	addi r31, r3, 0x2f8		      |	/* 00000018 00000158  3B E3 02 F8 */	addi r31, r3, 0x2f8
/* 0000001C 0000005C  C3 E9 00 00 */	lfs f31, lbl_802810B8@l(r9)	      |	/* 0000001C 0000015C  C3 E9 00 00 */	lfs f31, lbl_802810B8@l(r9)
/* 00000020 00000060  7F E3 FB 78 */	mr r3, r31			      |	/* 00000020 00000160  7F E3 FB 78 */	mr r3, r31
/* 00000024 00000064  48 00 00 01 */	bl "size__Q25x_std192list<Q25x_std72p |	/* 00000024 00000164  48 00 00 01 */	bl list_size_safe
/* 00000028 00000068  2C 03 00 00 */	cmpwi r3, 0x0			      |	/* 00000028 00000168  2C 03 00 00 */	cmpwi r3, 0x0
/* 0000002C 0000006C  40 81 00 C0 */	ble .L_000000EC			      |	/* 0000002C 0000016C  40 81 00 EC */	ble .text+0xEC
/* 00000030 00000070  3B C1 00 08 */	addi r30, r1, 0x8		      |	/* 00000030 00000170  3B C1 00 10 */	addi r30, r1, 0x10
/* 00000034 00000074  7F E4 FB 78 */	mr r4, r31			      |	/* 00000034 00000174  7F E4 FB 78 */	mr r4, r31
/* 00000038 00000078  7F C3 F3 78 */	mr r3, r30			      |	/* 00000038 00000178  7F C3 F3 78 */	mr r3, r30
/* 0000003C 0000007C  4C C6 31 82 */	crclr cr1eq			      |	/* 0000003C 0000017C  7F FD FB 78 */	mr r29, r31
/* 00000040 00000080  48 00 00 01 */	bl fn_802545F8			      |	/* 00000040 00000180  4C C6 31 82 */	crclr cr1eq
/* 00000044 00000084  7F FD FB 78 */	mr r29, r31			      |	/* 00000044 00000184  48 00 00 01 */	bl fn_802545F8
/* 00000048 00000088  3B E1 00 0C */	addi r31, r1, 0xc		      |	/* 00000048 00000188  3B E1 00 14 */	addi r31, r1, 0x14
/* 0000004C 0000008C  48 00 00 70 */	b .L_000000BC			      |	/* 0000004C 0000018C  48 00 00 BC */	b .text+0xBC
.L_00000050:								      |	/* 00000050 00000190  7F C3 F3 78 */	mr r3, r30
/* 00000050 00000090  7F C3 F3 78 */	mr r3, r30			      |	/* 00000054 00000194  48 00 00 01 */	bl Info_safe
/* 00000054 00000094  48 00 00 01 */	bl "Info__70CActorInfoList<6CActor,Q2 |	/* 00000058 00000198  3D 20 00 00 */	lis r9, lbl_802810B8@ha
/* 00000058 00000098  3D 20 00 00 */	lis r9, lbl_802810B8@ha		      |	/* 0000005C 0000019C  C0 03 00 00 */	lfs f0, 0x0(r3)
/* 0000005C 0000009C  C0 03 00 00 */	lfs f0, 0x0(r3)			      |	/* 00000060 000001A0  C1 89 00 00 */	lfs f12, lbl_802810B8@l(r9)
/* 00000060 000000A0  C1 89 00 00 */	lfs f12, lbl_802810B8@l(r9)	      |	/* 00000064 000001A4  FC 00 60 00 */	fcmpu cr0, f0, f12
/* 00000064 000000A4  FC 00 60 00 */	fcmpu cr0, f0, f12		      |	/* 00000068 000001A8  40 80 00 70 */	bge .L_000000D8
/* 00000068 000000A8  40 80 00 08 */	bge .L_00000070			      |	/* 0000006C 000001AC  FC 00 00 50 */	fneg f0, f0
/* 0000006C 000000AC  FC 00 00 50 */	fneg f0, f0			      |	/* 00000070 000001B0  FD A0 00 90 */	fmr f13, f0
.L_00000070:								      |	/* 00000074 000001B4  FC 1F 00 00 */	fcmpu cr0, f31, f0
/* 00000070 000000B0  FD A0 00 90 */	fmr f13, f0			      |	/* 00000078 000001B8  4C 62 0B 82 */	cror un, eq, gt
/* 00000074 000000B4  FC 1F 00 00 */	fcmpu cr0, f31, f0		      |	/* 0000007C 000001BC  40 83 00 84 */	bns .L_00000100
/* 00000078 000000B8  4C 62 0B 82 */	cror un, eq, gt			      |	/* 00000080 000001C0  FD A0 F8 90 */	fmr f13, f31
/* 0000007C 000000BC  40 83 00 08 */	bns .L_00000084			      |	/* 00000084 000001C4  C0 03 00 04 */	lfs f0, 0x4(r3)
/* 00000080 000000C0  FD A0 F8 90 */	fmr f13, f31			      |	/* 00000088 000001C8  FF E0 68 90 */	fmr f31, f13
.L_00000084:								      |	/* 0000008C 000001CC  FC 00 60 00 */	fcmpu cr0, f0, f12
/* 00000084 000000C4  C0 03 00 04 */	lfs f0, 0x4(r3)			      |	/* 00000090 000001D0  40 80 00 98 */	bge .text+0x98
/* 00000088 000000C8  FF E0 68 90 */	fmr f31, f13			      |	/* 00000094 000001D4  FC 00 00 50 */	fneg f0, f0
/* 0000008C 000000CC  FC 00 60 00 */	fcmpu cr0, f0, f12		      |	/* 00000098 000001D8  FD A0 00 90 */	fmr f13, f0
/* 00000090 000000D0  40 80 00 08 */	bge .L_00000098			      |	/* 0000009C 000001DC  FC 1F 00 00 */	fcmpu cr0, f31, f0
/* 00000094 000000D4  FC 00 00 50 */	fneg f0, f0			      |	/* 000000A0 000001E0  4C 62 0B 82 */	cror un, eq, gt
.L_00000098:								      |	/* 000000A4 000001E4  40 83 00 AC */	bns .text+0xAC
/* 00000098 000000D8  FD A0 00 90 */	fmr f13, f0			      |	/* 000000A8 000001E8  FD A0 F8 90 */	fmr f13, f31
/* 0000009C 000000DC  FC 1F 00 00 */	fcmpu cr0, f31, f0		      |	/* 000000AC 000001EC  81 21 00 10 */	lwz r9, 0x10(r1)
/* 000000A0 000000E0  4C 62 0B 82 */	cror un, eq, gt			      |	/* 000000B0 000001F0  FF E0 68 90 */	fmr f31, f13
/* 000000A4 000000E4  40 83 00 08 */	bns .L_000000AC			      |	/* 000000B4 000001F4  80 09 00 00 */	lwz r0, 0x0(r9)
/* 000000A8 000000E8  FD A0 F8 90 */	fmr f13, f31			      |	/* 000000B8 000001F8  90 01 00 10 */	stw r0, 0x10(r1)
.L_000000AC:								      |	/* 000000BC 000001FC  7F E3 FB 78 */	mr r3, r31
/* 000000AC 000000EC  81 21 00 08 */	lwz r9, 0x8(r1)			      |	/* 000000C0 00000200  7F A4 EB 78 */	mr r4, r29
/* 000000B0 000000F0  FF E0 68 90 */	fmr f31, f13			      |	/* 000000C4 00000204  4C C6 31 82 */	crclr cr1eq
/* 000000B4 000000F4  80 09 00 00 */	lwz r0, 0x0(r9)			      |	/* 000000C8 00000208  48 00 00 01 */	bl fn_80254608
/* 000000B8 000000F8  90 01 00 08 */	stw r0, 0x8(r1)			      |	/* 000000CC 0000020C  81 21 00 10 */	lwz r9, 0x10(r1)
.L_000000BC:								      |	/* 000000D0 00000210  39 60 00 01 */	li r11, 0x1
/* 000000BC 000000FC  7F E3 FB 78 */	mr r3, r31			      |	/* 000000D4 00000214  80 01 00 14 */	lwz r0, 0x14(r1)
/* 000000C0 00000100  7F A4 EB 78 */	mr r4, r29			      |	.L_000000D8:
/* 000000C4 00000104  4C C6 31 82 */	crclr cr1eq			      |	/* 000000D8 00000218  7C 09 00 00 */	cmpw r9, r0
/* 000000C8 00000108  48 00 00 01 */	bl fn_80254608			      |	/* 000000DC 0000021C  40 82 00 E4 */	bne .text+0xE4
/* 000000CC 0000010C  81 21 00 08 */	lwz r9, 0x8(r1)			      |	/* 000000E0 00000220  39 60 00 00 */	li r11, 0x0
/* 000000D0 00000110  39 60 00 01 */	li r11, 0x1			      |	/* 000000E4 00000224  2C 0B 00 00 */	cmpwi r11, 0x0
/* 000000D4 00000114  80 01 00 0C */	lwz r0, 0xc(r1)			      |	/* 000000E8 00000228  40 82 00 50 */	bne .text+0x50
/* 000000D8 00000118  7C 09 00 00 */	cmpw r9, r0			      |	/* 000000EC 0000022C  FC 20 F8 90 */	fmr f1, f31
/* 000000DC 0000011C  40 82 00 08 */	bne .L_000000E4			      |	/* 000000F0 00000230  80 01 00 34 */	lwz r0, 0x34(r1)
/* 000000E0 00000120  39 60 00 00 */	li r11, 0x0			      |	/* 000000F4 00000234  7C 08 03 A6 */	mtlr r0
.L_000000E4:								      |	/* 000000F8 00000238  BB A1 00 1C */	lmw r29, 0x1c(r1)
/* 000000E4 00000124  2C 0B 00 00 */	cmpwi r11, 0x0			      |	/* 000000FC 0000023C  CB E1 00 28 */	lfd f31, 0x28(r1)
/* 000000E8 00000128  40 82 FF 68 */	bne .L_00000050			      |	.L_00000100:
.L_000000EC:								      |	/* 00000100 00000240  38 21 00 30 */	addi r1, r1, 0x30
/* 000000EC 0000012C  FC 20 F8 90 */	fmr f1, f31			      |	/* 00000104 00000244  4E 80 00 20 */	blr
/* 000000F0 00000130  80 01 00 34 */	lwz r0, 0x34(r1)		      <
/* 000000F4 00000134  7C 08 03 A6 */	mtlr r0				      <
/* 000000F8 00000138  BB A1 00 1C */	lmw r29, 0x1c(r1)		      <
/* 000000FC 0000013C  CB E1 00 28 */	lfd f31, 0x28(r1)		      <
/* 00000100 00000140  38 21 00 30 */	addi r1, r1, 0x30		      <
/* 00000104 00000144  4E 80 00 20 */	blr				      <
.endfn fn_801AD12C								.endfn fn_801AD12C

```

## late experiments

```text
0 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
1 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
2 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
3 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
4 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
5 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
6 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
7 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
8 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
9 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
10 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
11 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
```

## temp experiments

```text
0 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
1 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
2 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
3 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
4 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
5 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
6 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
7 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
8 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
9 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
10 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
11 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
```

## out experiments

```text
0 FAIL fn_801AD12C size 260/264
1 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
2 FAIL fn_801AD12C size 260/264
3 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
4 FAIL fn_801AD12C size 260/264
5 FAIL fn_801AD12C 55/66 first@0000 reloc=None/None
6 FAIL fn_801AD12C size 260/264
7 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
```

## slot experiments

```text
0 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
1 FAIL fn_801AD12C size 256/264
2 FAIL fn_801AD12C size 260/264
3 FAIL fn_801AD12C size 260/264
```

## nested experiments

```text
0 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
1 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
2 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
3 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
4 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
5 FAIL fn_801AD12C 57/66 first@0030 reloc=None/None
```

## Persistent candidates

The source candidates and result JSON files are saved in analysis-notes/candidates/fn_801ad12c-focus. Explicit output-buffer prototypes and volatile iterator variants are diagnostic probes. Their ABI and access semantics require review before production use.
