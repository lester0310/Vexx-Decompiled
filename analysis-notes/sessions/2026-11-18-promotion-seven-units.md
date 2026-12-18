# Seven-unit promotion investigation — 2026-11-18

Reviewed manual-three-near-matches-2026-11-17.md, fn_801ad12c-pointer-lifetime-2026-11-17.md and the compiler lever playbook before testing.

Stock ProDG 3.9.3 through the existing evaluate() compile/verify harness, -O2 -G0, strict tools/verify_unit.py --all. Candidates were hand-designed and locally generated. No LLM candidate runner was used.

## Outcome

78 candidate compilations plus seven baseline compilations. No exact matches. All candidates compiled. All seven units remain NonMatching. The only applied game-source edit removes redundant register pins from fn_8019ec60 while retaining 33/36. The applied form passed tools/asmcheck.py game/fn_8019ec60 with zero asm instructions. Full DOL promotion gates were not run because no candidate passed the strict object gate.

## Source and assembly evidence

## fn_801b49c8

Direct callee/adjustment expressions preserve the 56/58 residual. Moving the global value read into the argument list regresses to 53/58. The alternate indirect-return-type declarations are ABI hypotheses requiring callee evidence before production use.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct0_0 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct0_1 | FAIL fn_801B49C8 53/58 first@0028 reloc=None/None |

| direct0_2 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct1_0 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct1_1 | FAIL fn_801B49C8 53/58 first@0028 reloc=None/None |

| direct1_2 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct2_0 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct2_1 | FAIL fn_801B49C8 53/58 first@0028 reloc=None/None |

| direct2_2 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct3_0 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

| direct3_1 | FAIL fn_801B49C8 53/58 first@0028 reloc=None/None |

| direct3_2 | FAIL fn_801B49C8 56/58 first@003c reloc=None/None |

### Current production source

```cpp
extern "C" {
extern void* lbl_802A7C20;
void* Player__6CLevelCFi(void*, int);
int fn_800D3F30(void*);

int fn_801B49C8(void* thisPtr, void* arg2, int arg3) {
    char* p = (char*)thisPtr;
    if (arg3 == 8) {
        void* level = *(void**)(p + 0x58);
        char* player = (char*)Player__6CLevelCFi(level, 0);
        void* val = lbl_802A7C20;
        *(int*)(player + 0xA5C) = 0x7FFFFFFF;

        struct VMethod1 {
            short delta;
            short dummy;
            void (*fn)(void*, int, void*, void*);
        };
        char* vtable = *(char**)(p + 0x260);
        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
        short offset1 = m1->delta;
        char* target1 = p + offset1;
        m1->fn(target1, 6, p, val);

        vtable = *(char**)(p + 0x260);
        typedef void (*VFunc2)(void*);
        VFunc2 vfunc2 = *(VFunc2*)(vtable + 0x3A4);
        short offset2 = *(short*)(vtable + 0x3A0);
        vfunc2(p + offset2);

        char* target = *(char**)(p + 0x144);
        *(int*)(p + 0x640) = 0;
        *(int*)(p + 0x638) = 0;
        *(int*)(p + 0x634) = 0;
        bool hasTarget = target != 0;
        if (hasTarget) {
            *(int*)(target + 0x24) = 0;
        }

        vtable = *(char**)(p + 0x260);
        short offset3 = *(short*)(vtable + 0x260);
        typedef void (*VFunc3)(void*, int);
        VFunc3 vfunc3 = *(VFunc3*)(vtable + 0x264);
        vfunc3(p + offset3, 0xD);
    } else {
        return fn_800D3F30(thisPtr);
    }
    return 0;
}
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_801b49c8.cpp"							      |	.file "fn_801b49c8_baseline.cpp"

# 0x00000000..0x000000E8 | size: 0xE8						# 0x00000000..0x000000E8 | size: 0xE8
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0xE8							# .text:0x0 | size: 0xE8
.fn fn_801B49C8, global								.fn fn_801B49C8, global
/* 00000000 00000040  94 21 FF F0 */	stwu r1, -0x10(r1)		      |	/* 00000000 00000118  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 0000011C  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  93 E1 00 0C */	stw r31, 0xc(r1)		      |	/* 00000008 00000120  93 E1 00 0C */	stw r31, 0xc(r1)
/* 0000000C 0000004C  90 01 00 14 */	stw r0, 0x14(r1)		      |	/* 0000000C 00000124  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000010 00000050  7C 7F 1B 78 */	mr r31, r3			      |	/* 00000010 00000128  7C 7F 1B 78 */	mr r31, r3
/* 00000014 00000054  2C 05 00 08 */	cmpwi r5, 0x8			      |	/* 00000014 0000012C  2C 05 00 08 */	cmpwi r5, 0x8
/* 00000018 00000058  40 82 00 AC */	bne .L_000000C4			      |	/* 00000018 00000130  40 82 00 C4 */	bne .L_000000DC
/* 0000001C 0000005C  80 7F 00 58 */	lwz r3, 0x58(r31)		      |	/* 0000001C 00000134  80 7F 00 58 */	lwz r3, 0x58(r31)
/* 00000020 00000060  38 80 00 00 */	li r4, 0x0			      |	/* 00000020 00000138  38 80 00 00 */	li r4, 0x0
/* 00000024 00000064  48 00 00 01 */	bl Player__6CLevelCFi		      |	/* 00000024 0000013C  48 00 00 01 */	bl Player__6CLevelCFi
/* 00000028 00000068  3D 20 00 00 */	lis r9, lbl_802A7C20@ha		      |	/* 00000028 00000140  3D 20 00 00 */	lis r9, lbl_802A7C20@ha
/* 0000002C 0000006C  3C 00 7F FF */	lis r0, 0x7fff			      |	/* 0000002C 00000144  3C 00 7F FF */	lis r0, 0x7fff
/* 00000030 00000070  80 C9 00 00 */	lwz r6, lbl_802A7C20@l(r9)	      |	/* 00000030 00000148  80 C9 00 00 */	lwz r6, lbl_802A7C20@l(r9)
/* 00000034 00000074  60 00 FF FF */	ori r0, r0, 0xffff		      |	/* 00000034 0000014C  60 00 FF FF */	ori r0, r0, 0xffff
/* 00000038 00000078  90 03 0A 5C */	stw r0, 0xa5c(r3)		      |	/* 00000038 00000150  90 03 0A 5C */	stw r0, 0xa5c(r3)
/* 0000003C 0000007C  38 80 00 06 */	li r4, 0x6			      |	/* 0000003C 00000154  7F E5 FB 78 */	mr r5, r31
/* 00000040 00000080  7F E5 FB 78 */	mr r5, r31			      |	/* 00000040 00000158  38 80 00 06 */	li r4, 0x6
/* 00000044 00000084  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 00000044 0000015C  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000048 00000088  80 09 00 6C */	lwz r0, 0x6c(r9)		      |	/* 00000048 00000160  80 09 00 6C */	lwz r0, 0x6c(r9)
/* 0000004C 0000008C  A8 69 00 68 */	lha r3, 0x68(r9)		      |	/* 0000004C 00000164  A8 69 00 68 */	lha r3, 0x68(r9)
/* 00000050 00000090  7C 08 03 A6 */	mtlr r0				      |	/* 00000050 00000168  7C 08 03 A6 */	mtlr r0
/* 00000054 00000094  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 00000054 0000016C  7C 7F 1A 14 */	add r3, r31, r3
/* 00000058 00000098  4E 80 00 21 */	blrl				      |	/* 00000058 00000170  4E 80 00 21 */	blrl
/* 0000005C 0000009C  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 0000005C 00000174  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000060 000000A0  80 09 03 A4 */	lwz r0, 0x3a4(r9)		      |	/* 00000060 00000178  80 09 03 A4 */	lwz r0, 0x3a4(r9)
/* 00000064 000000A4  A8 69 03 A0 */	lha r3, 0x3a0(r9)		      |	/* 00000064 0000017C  A8 69 03 A0 */	lha r3, 0x3a0(r9)
/* 00000068 000000A8  7C 08 03 A6 */	mtlr r0				      |	/* 00000068 00000180  7C 08 03 A6 */	mtlr r0
/* 0000006C 000000AC  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 0000006C 00000184  7C 7F 1A 14 */	add r3, r31, r3
/* 00000070 000000B0  4E 80 00 21 */	blrl				      |	/* 00000070 00000188  4E 80 00 21 */	blrl
/* 00000074 000000B4  81 3F 01 44 */	lwz r9, 0x144(r31)		      |	/* 00000074 0000018C  81 3F 01 44 */	lwz r9, 0x144(r31)
/* 00000078 000000B8  38 00 00 00 */	li r0, 0x0			      |	/* 00000078 00000190  38 00 00 00 */	li r0, 0x0
/* 0000007C 000000BC  90 1F 06 40 */	stw r0, 0x640(r31)		      |	/* 0000007C 00000194  90 1F 06 40 */	stw r0, 0x640(r31)
/* 00000080 000000C0  39 60 00 01 */	li r11, 0x1			      |	/* 00000080 00000198  39 60 00 01 */	li r11, 0x1
/* 00000084 000000C4  90 1F 06 38 */	stw r0, 0x638(r31)		      |	/* 00000084 0000019C  90 1F 06 38 */	stw r0, 0x638(r31)
/* 00000088 000000C8  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 00000088 000001A0  2C 09 00 00 */	cmpwi r9, 0x0
/* 0000008C 000000CC  90 1F 06 34 */	stw r0, 0x634(r31)		      |	/* 0000008C 000001A4  90 1F 06 34 */	stw r0, 0x634(r31)
/* 00000090 000000D0  40 82 00 08 */	bne .L_00000098			      |	/* 00000090 000001A8  40 82 00 98 */	bne .text+0x98
/* 00000094 000000D4  39 60 00 00 */	li r11, 0x0			      |	/* 00000094 000001AC  39 60 00 00 */	li r11, 0x0
.L_00000098:								      |	/* 00000098 000001B0  2C 0B 00 00 */	cmpwi r11, 0x0
/* 00000098 000000D8  2C 0B 00 00 */	cmpwi r11, 0x0			      |	/* 0000009C 000001B4  41 82 00 A4 */	beq .text+0xA4
/* 0000009C 000000DC  41 82 00 08 */	beq .L_000000A4			      |	/* 000000A0 000001B8  90 09 00 24 */	stw r0, 0x24(r9)
/* 000000A0 000000E0  90 09 00 24 */	stw r0, 0x24(r9)		      |	/* 000000A4 000001BC  81 3F 02 60 */	lwz r9, 0x260(r31)
.L_000000A4:								      |	/* 000000A8 000001C0  38 80 00 0D */	li r4, 0xd
/* 000000A4 000000E4  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 000000AC 000001C4  A8 69 02 60 */	lha r3, 0x260(r9)
/* 000000A8 000000E8  38 80 00 0D */	li r4, 0xd			      |	/* 000000B0 000001C8  80 09 02 64 */	lwz r0, 0x264(r9)
/* 000000AC 000000EC  A8 69 02 60 */	lha r3, 0x260(r9)		      |	/* 000000B4 000001CC  7C 7F 1A 14 */	add r3, r31, r3
/* 000000B0 000000F0  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 000000B8 000001D0  7C 08 03 A6 */	mtlr r0
/* 000000B4 000000F4  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 000000BC 000001D4  4E 80 00 21 */	blrl
/* 000000B8 000000F8  7C 08 03 A6 */	mtlr r0				      |	/* 000000C0 000001D8  48 00 00 D0 */	b .text+0xD0
/* 000000BC 000000FC  4E 80 00 21 */	blrl				      |	/* 000000C4 000001DC  7F E3 FB 78 */	mr r3, r31
/* 000000C0 00000100  48 00 00 10 */	b .L_000000D0			      |	/* 000000C8 000001E0  48 00 00 01 */	bl fn_800D3F30
.L_000000C4:								      |	/* 000000CC 000001E4  48 00 00 D4 */	b .text+0xD4
/* 000000C4 00000104  7F E3 FB 78 */	mr r3, r31			      |	/* 000000D0 000001E8  38 60 00 00 */	li r3, 0x0
/* 000000C8 00000108  48 00 00 01 */	bl fn_800D3F30			      |	/* 000000D4 000001EC  80 01 00 14 */	lwz r0, 0x14(r1)
/* 000000CC 0000010C  48 00 00 08 */	b .L_000000D4			      |	/* 000000D8 000001F0  7C 08 03 A6 */	mtlr r0
.L_000000D0:								      |	.L_000000DC:
/* 000000D0 00000110  38 60 00 00 */	li r3, 0x0			      |	/* 000000DC 000001F4  83 E1 00 0C */	lwz r31, 0xc(r1)
.L_000000D4:								      |	/* 000000E0 000001F8  38 21 00 10 */	addi r1, r1, 0x10
/* 000000D4 00000114  80 01 00 14 */	lwz r0, 0x14(r1)		      |	/* 000000E4 000001FC  4E 80 00 20 */	blr
/* 000000D8 00000118  7C 08 03 A6 */	mtlr r0				      <
/* 000000DC 0000011C  83 E1 00 0C */	lwz r31, 0xc(r1)		      <
/* 000000E0 00000120  38 21 00 10 */	addi r1, r1, 0x10		      <
/* 000000E4 00000124  4E 80 00 20 */	blr				      <
.endfn fn_801B49C8								.endfn fn_801B49C8

```

### Tested source changes

#### direct0_0

```diff
--- baseline
+++ direct0_0
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        (*(void (**)(void*, int, void*, void*))(vtable + 0x6C))(p + *(short*)(vtable + 0x68), 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct0_1

```diff
--- baseline
+++ direct0_1
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        (*(void (**)(void*, int, void*, void*))(vtable + 0x6C))(p + *(short*)(vtable + 0x68), 6, p, lbl_802A7C20);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct0_2

```diff
--- baseline
+++ direct0_2
@@ -14,13 +14,10 @@
         struct VMethod1 {
             short delta;
             short dummy;
-            void (*fn)(void*, int, void*, void*);
+            int (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        (*(int (**)(void*, int, void*, void*))(vtable + 0x6C))(p + *(short*)(vtable + 0x68), 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct1_0

```diff
--- baseline
+++ direct1_0
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        (*(void (**)(void*, int, void*, void*))(vtable + 0x6C))(p + ((VMethod1*)(vtable + 0x68))->delta, 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct1_1

```diff
--- baseline
+++ direct1_1
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        (*(void (**)(void*, int, void*, void*))(vtable + 0x6C))(p + ((VMethod1*)(vtable + 0x68))->delta, 6, p, lbl_802A7C20);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct1_2

```diff
--- baseline
+++ direct1_2
@@ -14,13 +14,10 @@
         struct VMethod1 {
             short delta;
             short dummy;
-            void (*fn)(void*, int, void*, void*);
+            int (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        (*(int (**)(void*, int, void*, void*))(vtable + 0x6C))(p + ((VMethod1*)(vtable + 0x68))->delta, 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct2_0

```diff
--- baseline
+++ direct2_0
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        ((VMethod1*)(vtable + 0x68))->fn(p + *(short*)(vtable + 0x68), 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct2_1

```diff
--- baseline
+++ direct2_1
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        ((VMethod1*)(vtable + 0x68))->fn(p + *(short*)(vtable + 0x68), 6, p, lbl_802A7C20);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct2_2

```diff
--- baseline
+++ direct2_2
@@ -14,13 +14,10 @@
         struct VMethod1 {
             short delta;
             short dummy;
-            void (*fn)(void*, int, void*, void*);
+            int (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        ((VMethod1*)(vtable + 0x68))->fn(p + *(short*)(vtable + 0x68), 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct3_0

```diff
--- baseline
+++ direct3_0
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        ((VMethod1*)(vtable + 0x68))->fn(p + ((VMethod1*)(vtable + 0x68))->delta, 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct3_1

```diff
--- baseline
+++ direct3_1
@@ -17,10 +17,7 @@
             void (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        ((VMethod1*)(vtable + 0x68))->fn(p + ((VMethod1*)(vtable + 0x68))->delta, 6, p, lbl_802A7C20);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

#### direct3_2

```diff
--- baseline
+++ direct3_2
@@ -14,13 +14,10 @@
         struct VMethod1 {
             short delta;
             short dummy;
-            void (*fn)(void*, int, void*, void*);
+            int (*fn)(void*, int, void*, void*);
         };
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
+        ((VMethod1*)(vtable + 0x68))->fn(p + ((VMethod1*)(vtable + 0x68))->delta, 6, p, val);
 
         vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
```

## text_iterator_step

Pointer/scalar helper return declarations and assignment-in-condition forms all remain 71/74. Alternative helper declarations are research hypotheses, requiring confirmation against the callee ABI.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return0_0 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return0_1 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return0_2 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return1_0 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return1_1 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return1_2 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return2_0 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return2_1 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return2_2 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return3_0 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return3_1 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

| return3_2 | FAIL fn_801A0998 71/74 first@0040 reloc=None/None |

### Current production source

```cpp
struct Span {
    int m_pad;
    void* m_begin;
    void* m_end;
};

extern "C" {
extern void* _g_Game;
void fn_8023D040(void*);
void* fn_80083148(void*, int);
int fn_80082FB4();
void fn_0x8022473C(void*, int);
void fn_0x80226318(void*, const void*);
void fn_802532B8(void*, void*);
void fn_802532F8(void*, void*, void*);

void fn_801A0998(void* self) {
    char* p = (char*)self;
    fn_8023D040(p + 0x27C);
    char* p26c = p + 0x26C;
    short id = *(short*)(p26c + 4);
    void* c4 = *(void**)((char*)_g_Game + 0xC4);
    if (id == 0) return;
    if (fn_80083148(c4, id) == 0) return;

    unsigned short r0 = *(unsigned short*)(p26c + 6);
    int start = (r0 == 0) ? 1 : r0;

    int end;
    if (*(int*)(p + 0x274) == 0) {
        end = fn_80082FB4();
    } else {
        end = *(unsigned short*)(p + 0x276);
    }

    if ((unsigned int)end >= (unsigned int)start) {
        fn_0x8022473C(p + 0x27C, end - start + 1);
    }

    for (int cur = start; cur <= end; cur += *(int*)(p + 0x278)) {
        unsigned int val = ((unsigned int)(unsigned short)id << 16) | (unsigned short)cur;
        fn_0x80226318(p + 0x27C, &val);
    }

    switch (*(int*)(p + 0x268)) {
    case 0: {
        Span* span = (Span*)(p + 0x27C);
        fn_802532B8(span->m_begin, span->m_end);
        break;
    }
    case 1:
        break;
    case 2: {
        Span* span = (Span*)(p + 0x27C);
        int dummy;
        fn_802532F8(span->m_begin, span->m_end, &dummy);
        break;
    }
    }
}
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "text_iterator_step.cpp"						      |	.file "text_iterator_step_baseline.cpp"

# 0x00000000..0x00000128 | size: 0x128						# 0x00000000..0x00000128 | size: 0x128
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x128							# .text:0x0 | size: 0x128
.fn fn_801A0998, global								.fn fn_801A0998, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 000001A0  94 21 FF E0 */	stwu r1, -0x20(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 000001A4  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 000001A8  BF 81 00 10 */	stmw r28, 0x10(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 000001AC  90 01 00 24 */	stw r0, 0x24(r1)
/* 00000010 00000050  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000010 000001B0  7C 7E 1B 78 */	mr r30, r3
/* 00000014 00000054  38 7E 02 7C */	addi r3, r30, 0x27c		      |	/* 00000014 000001B4  38 7E 02 7C */	addi r3, r30, 0x27c
/* 00000018 00000058  3B FE 02 6C */	addi r31, r30, 0x26c		      |	/* 00000018 000001B8  3B FE 02 6C */	addi r31, r30, 0x26c
/* 0000001C 0000005C  48 00 00 01 */	bl fn_8023D040			      |	/* 0000001C 000001BC  48 00 00 01 */	bl fn_8023D040
/* 00000020 00000060  3D 20 00 00 */	lis r9, _g_Game@ha		      |	/* 00000020 000001C0  3D 20 00 00 */	lis r9, _g_Game@ha
/* 00000024 00000064  AB 9F 00 04 */	lha r28, 0x4(r31)		      |	/* 00000024 000001C4  AB 9F 00 04 */	lha r28, 0x4(r31)
/* 00000028 00000068  81 69 00 00 */	lwz r11, _g_Game@l(r9)		      |	/* 00000028 000001C8  81 69 00 00 */	lwz r11, _g_Game@l(r9)
/* 0000002C 0000006C  2C 1C 00 00 */	cmpwi r28, 0x0			      |	/* 0000002C 000001CC  2C 1C 00 00 */	cmpwi r28, 0x0
/* 00000030 00000070  80 6B 00 C4 */	lwz r3, 0xc4(r11)		      |	/* 00000030 000001D0  80 6B 00 C4 */	lwz r3, 0xc4(r11)
/* 00000034 00000074  41 82 00 E0 */	beq .L_00000114			      |	/* 00000034 000001D4  41 82 01 14 */	beq .text+0x114
/* 00000038 00000078  7F 84 E3 78 */	mr r4, r28			      |	/* 00000038 000001D8  7F 84 E3 78 */	mr r4, r28
/* 0000003C 0000007C  48 00 00 01 */	bl fn_80083148			      |	/* 0000003C 000001DC  48 00 00 01 */	bl fn_80083148
/* 00000040 00000080  7C 63 1B 79 */	mr. r3, r3			      |	/* 00000040 000001E0  2C 03 00 00 */	cmpwi r3, 0x0
/* 00000044 00000084  41 82 00 D0 */	beq .L_00000114			      |	/* 00000044 000001E4  41 82 01 14 */	beq .text+0x114
/* 00000048 00000088  A0 1F 00 06 */	lhz r0, 0x6(r31)		      |	/* 00000048 000001E8  A0 1F 00 06 */	lhz r0, 0x6(r31)
/* 0000004C 0000008C  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 0000004C 000001EC  3B E0 00 01 */	li r31, 0x1
/* 00000050 00000090  3B E0 00 01 */	li r31, 0x1			      |	/* 00000050 000001F0  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000054 00000094  41 82 00 08 */	beq .L_0000005C			      |	/* 00000054 000001F4  41 82 00 5C */	beq .L_000000B0
/* 00000058 00000098  7C 1F 03 78 */	mr r31, r0			      |	/* 00000058 000001F8  7C 1F 03 78 */	mr r31, r0
.L_0000005C:								      |	/* 0000005C 000001FC  80 1E 02 74 */	lwz r0, 0x274(r30)
/* 0000005C 0000009C  80 1E 02 74 */	lwz r0, 0x274(r30)		      |	/* 00000060 00000200  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000060 000000A0  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000064 00000204  40 82 00 74 */	bne .L_000000D8
/* 00000064 000000A4  40 82 00 10 */	bne .L_00000074			      |	/* 00000068 00000208  48 00 00 01 */	bl fn_80082FB4
/* 00000068 000000A8  48 00 00 01 */	bl fn_80082FB4			      |	/* 0000006C 0000020C  7C 7D 1B 78 */	mr r29, r3
/* 0000006C 000000AC  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000070 00000210  48 00 00 78 */	b .L_000000E8
/* 00000070 000000B0  48 00 00 08 */	b .L_00000078			      |	/* 00000074 00000214  A3 BE 02 76 */	lhz r29, 0x276(r30)
.L_00000074:								      |	/* 00000078 00000218  7C 1D F8 40 */	cmplw r29, r31
/* 00000074 000000B4  A3 BE 02 76 */	lhz r29, 0x276(r30)		      |	/* 0000007C 0000021C  41 80 00 90 */	blt .L_0000010C
.L_00000078:								      |	/* 00000080 00000220  7C 9F E8 50 */	subf r4, r31, r29
/* 00000078 000000B8  7C 1D F8 40 */	cmplw r29, r31			      |	/* 00000084 00000224  38 7E 02 7C */	addi r3, r30, 0x27c
/* 0000007C 000000BC  41 80 00 14 */	blt .L_00000090			      |	/* 00000088 00000228  38 84 00 01 */	addi r4, r4, 0x1
/* 00000080 000000C0  7C 9F E8 50 */	subf r4, r31, r29		      |	/* 0000008C 0000022C  48 00 00 01 */	bl fn_0x8022473C
/* 00000084 000000C4  38 7E 02 7C */	addi r3, r30, 0x27c		      |	/* 00000090 00000230  7C 1F E8 00 */	cmpw r31, r29
/* 00000088 000000C8  38 84 00 01 */	addi r4, r4, 0x1		      |	/* 00000094 00000234  41 81 00 C4 */	bgt .text+0xC4
/* 0000008C 000000CC  48 00 00 01 */	bl fn_0x8022473C		      |	/* 00000098 00000238  57 9C 80 1E */	slwi r28, r28, 16
.L_00000090:								      |	/* 0000009C 0000023C  57 E0 04 3E */	clrlwi r0, r31, 16
/* 00000090 000000D0  7C 1F E8 00 */	cmpw r31, r29			      |	/* 000000A0 00000240  38 7E 02 7C */	addi r3, r30, 0x27c
/* 00000094 000000D4  41 81 00 30 */	bgt .L_000000C4			      |	/* 000000A4 00000244  7F 80 03 78 */	or r0, r28, r0
/* 00000098 000000D8  57 9C 80 1E */	slwi r28, r28, 16		      |	/* 000000A8 00000248  38 81 00 08 */	addi r4, r1, 0x8
.L_0000009C:								      |	/* 000000AC 0000024C  90 01 00 08 */	stw r0, 0x8(r1)
/* 0000009C 000000DC  57 E0 04 3E */	clrlwi r0, r31, 16		      |	.L_000000B0:
/* 000000A0 000000E0  38 7E 02 7C */	addi r3, r30, 0x27c		      |	/* 000000B0 00000250  48 00 00 01 */	bl fn_0x80226318
/* 000000A4 000000E4  7F 80 03 78 */	or r0, r28, r0			      |	/* 000000B4 00000254  80 1E 02 78 */	lwz r0, 0x278(r30)
/* 000000A8 000000E8  38 81 00 08 */	addi r4, r1, 0x8		      |	/* 000000B8 00000258  7F FF 02 14 */	add r31, r31, r0
/* 000000AC 000000EC  90 01 00 08 */	stw r0, 0x8(r1)			      |	/* 000000BC 0000025C  7C 1F E8 00 */	cmpw r31, r29
/* 000000B0 000000F0  48 00 00 01 */	bl fn_0x80226318		      |	/* 000000C0 00000260  40 81 00 9C */	ble .text+0x9C
/* 000000B4 000000F4  80 1E 02 78 */	lwz r0, 0x278(r30)		      |	/* 000000C4 00000264  80 1E 02 68 */	lwz r0, 0x268(r30)
/* 000000B8 000000F8  7F FF 02 14 */	add r31, r31, r0		      |	/* 000000C8 00000268  2C 00 00 01 */	cmpwi r0, 0x1
/* 000000BC 000000FC  7C 1F E8 00 */	cmpw r31, r29			      |	/* 000000CC 0000026C  41 82 01 14 */	beq .text+0x114
/* 000000C0 00000100  40 81 FF DC */	ble .L_0000009C			      |	/* 000000D0 00000270  41 81 00 E0 */	bgt .text+0xE0
.L_000000C4:								      |	/* 000000D4 00000274  2C 00 00 00 */	cmpwi r0, 0x0
/* 000000C4 00000104  80 1E 02 68 */	lwz r0, 0x268(r30)		      |	.L_000000D8:
/* 000000C8 00000108  2C 00 00 01 */	cmpwi r0, 0x1			      |	/* 000000D8 00000278  41 82 00 EC */	beq .text+0xEC
/* 000000CC 0000010C  41 82 00 48 */	beq .L_00000114			      |	/* 000000DC 0000027C  48 00 01 14 */	b .text+0x114
/* 000000D0 00000110  41 81 00 10 */	bgt .L_000000E0			      |	/* 000000E0 00000280  2C 00 00 02 */	cmpwi r0, 0x2
/* 000000D4 00000114  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 000000E4 00000284  41 82 01 00 */	beq .text+0x100
/* 000000D8 00000118  41 82 00 14 */	beq .L_000000EC			      |	.L_000000E8:
/* 000000DC 0000011C  48 00 00 38 */	b .L_00000114			      |	/* 000000E8 00000288  48 00 01 14 */	b .text+0x114
.L_000000E0:								      |	/* 000000EC 0000028C  39 3E 02 7C */	addi r9, r30, 0x27c
/* 000000E0 00000120  2C 00 00 02 */	cmpwi r0, 0x2			      |	/* 000000F0 00000290  80 89 00 08 */	lwz r4, 0x8(r9)
/* 000000E4 00000124  41 82 00 1C */	beq .L_00000100			      |	/* 000000F4 00000294  80 69 00 04 */	lwz r3, 0x4(r9)
/* 000000E8 00000128  48 00 00 2C */	b .L_00000114			      |	/* 000000F8 00000298  48 00 00 01 */	bl fn_802532B8
.L_000000EC:								      |	/* 000000FC 0000029C  48 00 01 14 */	b .text+0x114
/* 000000EC 0000012C  39 3E 02 7C */	addi r9, r30, 0x27c		      |	/* 00000100 000002A0  39 3E 02 7C */	addi r9, r30, 0x27c
/* 000000F0 00000130  80 89 00 08 */	lwz r4, 0x8(r9)			      |	/* 00000104 000002A4  38 A1 00 0C */	addi r5, r1, 0xc
/* 000000F4 00000134  80 69 00 04 */	lwz r3, 0x4(r9)			      |	/* 00000108 000002A8  80 89 00 08 */	lwz r4, 0x8(r9)
/* 000000F8 00000138  48 00 00 01 */	bl fn_802532B8			      |	.L_0000010C:
/* 000000FC 0000013C  48 00 00 18 */	b .L_00000114			      |	/* 0000010C 000002AC  80 69 00 04 */	lwz r3, 0x4(r9)
.L_00000100:								      |	/* 00000110 000002B0  48 00 00 01 */	bl fn_802532F8
/* 00000100 00000140  39 3E 02 7C */	addi r9, r30, 0x27c		      |	/* 00000114 000002B4  80 01 00 24 */	lwz r0, 0x24(r1)
/* 00000104 00000144  38 A1 00 0C */	addi r5, r1, 0xc		      |	/* 00000118 000002B8  7C 08 03 A6 */	mtlr r0
/* 00000108 00000148  80 89 00 08 */	lwz r4, 0x8(r9)			      |	/* 0000011C 000002BC  BB 81 00 10 */	lmw r28, 0x10(r1)
/* 0000010C 0000014C  80 69 00 04 */	lwz r3, 0x4(r9)			      |	/* 00000120 000002C0  38 21 00 20 */	addi r1, r1, 0x20
/* 00000110 00000150  48 00 00 01 */	bl fn_802532F8			      |	/* 00000124 000002C4  4E 80 00 20 */	blr
.L_00000114:								      <
/* 00000114 00000154  80 01 00 24 */	lwz r0, 0x24(r1)		      <
/* 00000118 00000158  7C 08 03 A6 */	mtlr r0				      <
/* 0000011C 0000015C  BB 81 00 10 */	lmw r28, 0x10(r1)		      <
/* 00000120 00000160  38 21 00 20 */	addi r1, r1, 0x20		      <
/* 00000124 00000164  4E 80 00 20 */	blr				      <
.endfn fn_801A0998								.endfn fn_801A0998

```

### Tested source changes

#### return0_0

```diff
--- baseline
+++ return0_0
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+char* fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
```

#### return0_1

```diff
--- baseline
+++ return0_1
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+char* fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    char* found = fn_80083148(c4, id); if (!found) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return0_2

```diff
--- baseline
+++ return0_2
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+char* fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    char* found; if ((found = fn_80083148(c4, id)) == 0) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return1_0

```diff
--- baseline
+++ return1_0
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+int fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
```

#### return1_1

```diff
--- baseline
+++ return1_1
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+int fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    int found = fn_80083148(c4, id); if (!found) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return1_2

```diff
--- baseline
+++ return1_2
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+int fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    int found; if ((found = fn_80083148(c4, id)) == 0) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return2_0

```diff
--- baseline
+++ return2_0
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+unsigned int fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
```

#### return2_1

```diff
--- baseline
+++ return2_1
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+unsigned int fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    unsigned int found = fn_80083148(c4, id); if (!found) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return2_2

```diff
--- baseline
+++ return2_2
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+unsigned int fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    unsigned int found; if ((found = fn_80083148(c4, id)) == 0) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return3_0

```diff
--- baseline
+++ return3_0
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+bool fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
```

#### return3_1

```diff
--- baseline
+++ return3_1
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+bool fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    bool found = fn_80083148(c4, id); if (!found) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

#### return3_2

```diff
--- baseline
+++ return3_2
@@ -7,7 +7,7 @@
 extern "C" {
 extern void* _g_Game;
 void fn_8023D040(void*);
-void* fn_80083148(void*, int);
+bool fn_80083148(void*, int);
 int fn_80082FB4();
 void fn_0x8022473C(void*, int);
 void fn_0x80226318(void*, const void*);
@@ -21,7 +21,7 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    bool found; if ((found = fn_80083148(c4, id)) == 0) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
     int start = (r0 == 0) ? 1 : r0;
```

## fn_8019ec60

The two production register pins are redundant. The pin-free baseline has the same 33/36 score and was applied. Independent store permutations and a named actor alias retain 33/36. Deferring the level load to the argument list changes allocation and regresses to 27/36. Alternative unused return declarations were research-only.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| nopins0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| nopins1 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| nopins2 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| nopins3 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| nopins4 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| nopins5 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores0_0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores0_1 | FAIL fn_8019EC60 27/36 first@0010 reloc=None/None |

| stores1_0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores1_1 | FAIL fn_8019EC60 27/36 first@0010 reloc=None/None |

| stores2_0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores2_1 | FAIL fn_8019EC60 27/36 first@0010 reloc=None/None |

| stores3_0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores3_1 | FAIL fn_8019EC60 27/36 first@0010 reloc=None/None |

| stores4_0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores4_1 | FAIL fn_8019EC60 27/36 first@0010 reloc=None/None |

| stores5_0 | FAIL fn_8019EC60 33/36 first@0044 reloc=None/None |

| stores5_1 | FAIL fn_8019EC60 27/36 first@0010 reloc=None/None |

### Current production source

```cpp

extern "C" {
extern void* lbl_802B6CC0;
void* __nw__FUi(unsigned int);
void fn_801F06D0(void*, int);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void fn_801936B4(void*, void*);

void* fn_8019EC60(char* self, void* arg) {
    char* s = self;
    void* a = arg;
    char* actor = (char*)__nw__FUi(0x2F0);
    fn_801F06D0(actor, 1);
    void* level = *(void**)(s + 0x58);
    volatile char dummy = actor[0x2E9];
    
    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));

    char* vtable = *(char**)(actor + 0x260);
    short offset = *(short*)(vtable + 0x318);
    typedef void (*VFunc)(void*);
    VFunc vf = *(VFunc*)(vtable + 0x31C);
    vf(actor + offset);

    fn_801936B4(a, actor);
    return actor;
}
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019ec60.cpp"							      |	.file "fn_8019ec60_baseline.cpp"

# 0x00000000..0x00000090 | size: 0x90						# 0x00000000..0x00000090 | size: 0x90
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x90							# .text:0x0 | size: 0x90
.fn fn_8019EC60, global								.fn fn_8019EC60, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 00000160  94 21 FF E0 */	stwu r1, -0x20(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000164  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 00000168  BF 81 00 10 */	stmw r28, 0x10(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 0000016C  90 01 00 24 */	stw r0, 0x24(r1)
/* 00000010 00000050  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000010 00000170  7C 7D 1B 78 */	mr r29, r3
/* 00000014 00000054  7C 9C 23 78 */	mr r28, r4			      |	/* 00000014 00000174  7C 9C 23 78 */	mr r28, r4
/* 00000018 00000058  38 60 02 F0 */	li r3, 0x2f0			      |	/* 00000018 00000178  38 60 02 F0 */	li r3, 0x2f0
/* 0000001C 0000005C  48 00 00 01 */	bl __nw__FUi			      |	/* 0000001C 0000017C  48 00 00 01 */	bl __nw__FUi
/* 00000020 00000060  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000020 00000180  7C 7E 1B 78 */	mr r30, r3
/* 00000024 00000064  38 80 00 01 */	li r4, 0x1			      |	/* 00000024 00000184  38 80 00 01 */	li r4, 0x1
/* 00000028 00000068  48 00 00 01 */	bl fn_801F06D0			      |	/* 00000028 00000188  48 00 00 01 */	bl fn_801F06D0
/* 0000002C 0000006C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)		      |	/* 0000002C 0000018C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha		      |	/* 00000030 00000190  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha
/* 00000034 00000074  80 7D 00 58 */	lwz r3, 0x58(r29)		      |	/* 00000034 00000194  80 7D 00 58 */	lwz r3, 0x58(r29)
/* 00000038 00000078  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l	      |	/* 00000038 00000198  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l
/* 0000003C 0000007C  98 01 00 08 */	stb r0, 0x8(r1)			      |	/* 0000003C 0000019C  98 01 00 08 */	stb r0, 0x8(r1)
/* 00000040 00000080  38 A0 00 00 */	li r5, 0x0			      |	/* 00000040 000001A0  38 A0 00 00 */	li r5, 0x0
/* 00000044 00000084  7F C4 F3 78 */	mr r4, r30			      |	/* 00000044 000001A4  93 9E 02 68 */	stw r28, 0x268(r30)
/* 00000048 00000088  91 3E 02 60 */	stw r9, 0x260(r30)		      |	/* 00000048 000001A8  7F C4 F3 78 */	mr r4, r30
/* 0000004C 0000008C  93 9E 02 68 */	stw r28, 0x268(r30)		      |	/* 0000004C 000001AC  91 3E 02 60 */	stw r9, 0x260(r30)
/* 00000050 00000090  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct |	/* 00000050 000001B0  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct
/* 00000054 00000094  81 3E 02 60 */	lwz r9, 0x260(r30)		      |	/* 00000054 000001B4  81 3E 02 60 */	lwz r9, 0x260(r30)
/* 00000058 00000098  A8 69 03 18 */	lha r3, 0x318(r9)		      |	/* 00000058 000001B8  A8 69 03 18 */	lha r3, 0x318(r9)
/* 0000005C 0000009C  80 09 03 1C */	lwz r0, 0x31c(r9)		      |	/* 0000005C 000001BC  80 09 03 1C */	lwz r0, 0x31c(r9)
/* 00000060 000000A0  7C 7E 1A 14 */	add r3, r30, r3			      |	/* 00000060 000001C0  7C 7E 1A 14 */	add r3, r30, r3
/* 00000064 000000A4  7C 08 03 A6 */	mtlr r0				      |	/* 00000064 000001C4  7C 08 03 A6 */	mtlr r0
/* 00000068 000000A8  4E 80 00 21 */	blrl				      |	/* 00000068 000001C8  4E 80 00 21 */	blrl
/* 0000006C 000000AC  7F 83 E3 78 */	mr r3, r28			      |	/* 0000006C 000001CC  7F 83 E3 78 */	mr r3, r28
/* 00000070 000000B0  7F C4 F3 78 */	mr r4, r30			      |	/* 00000070 000001D0  7F C4 F3 78 */	mr r4, r30
/* 00000074 000000B4  48 00 00 01 */	bl fn_801936B4			      |	/* 00000074 000001D4  48 00 00 01 */	bl fn_801936B4
/* 00000078 000000B8  7F C3 F3 78 */	mr r3, r30			      |	/* 00000078 000001D8  7F C3 F3 78 */	mr r3, r30
/* 0000007C 000000BC  80 01 00 24 */	lwz r0, 0x24(r1)		      |	/* 0000007C 000001DC  80 01 00 24 */	lwz r0, 0x24(r1)
/* 00000080 000000C0  7C 08 03 A6 */	mtlr r0				      |	/* 00000080 000001E0  7C 08 03 A6 */	mtlr r0
/* 00000084 000000C4  BB 81 00 10 */	lmw r28, 0x10(r1)		      |	/* 00000084 000001E4  BB 81 00 10 */	lmw r28, 0x10(r1)
/* 00000088 000000C8  38 21 00 20 */	addi r1, r1, 0x20		      |	/* 00000088 000001E8  38 21 00 20 */	addi r1, r1, 0x20
/* 0000008C 000000CC  4E 80 00 20 */	blr				      |	/* 0000008C 000001EC  4E 80 00 20 */	blr
.endfn fn_8019EC60								.endfn fn_8019EC60

```

### Tested source changes

#### nopins0

```diff
--- baseline
+++ nopins0
@@ -7,8 +7,8 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
```

#### nopins1

```diff
--- baseline
+++ nopins1
@@ -2,13 +2,13 @@
 extern "C" {
 extern void* lbl_802B6CC0;
 void* __nw__FUi(unsigned int);
-void fn_801F06D0(void*, int);
+void* fn_801F06D0(void*, int);
 void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
```

#### nopins2

```diff
--- baseline
+++ nopins2
@@ -4,11 +4,11 @@
 void* __nw__FUi(unsigned int);
 void fn_801F06D0(void*, int);
 void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
-void fn_801936B4(void*, void*);
+void* fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
```

#### nopins3

```diff
--- baseline
+++ nopins3
@@ -2,13 +2,13 @@
 extern "C" {
 extern void* lbl_802B6CC0;
 void* __nw__FUi(unsigned int);
-void fn_801F06D0(void*, int);
+void* fn_801F06D0(void*, int);
 void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
-void fn_801936B4(void*, void*);
+void* fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
```

#### nopins4

```diff
--- baseline
+++ nopins4
@@ -7,9 +7,9 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
-    char* actor = (char*)__nw__FUi(0x2F0);
+    char* s = self;
+    void* a = arg;
+    char* actor; actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
```

#### nopins5

```diff
--- baseline
+++ nopins5
@@ -2,14 +2,14 @@
 extern "C" {
 extern void* lbl_802B6CC0;
 void* __nw__FUi(unsigned int);
-void fn_801F06D0(void*, int);
+void* fn_801F06D0(void*, int);
 void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
-    char* actor = (char*)__nw__FUi(0x2F0);
+    char* s = self;
+    void* a = arg;
+    char* actor; actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
```

#### stores0_0

```diff
--- baseline
+++ stores0_0
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x268) = a;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    void* spawned = actor;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores0_1

```diff
--- baseline
+++ stores0_1
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
-    void* level = *(void**)(s + 0x58);
+    
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x268) = a;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    void* spawned = actor;
+    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(s + 0x58), spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores1_0

```diff
--- baseline
+++ stores1_0
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x268) = a;
+    void* spawned = actor;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores1_1

```diff
--- baseline
+++ stores1_1
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
-    void* level = *(void**)(s + 0x58);
+    
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x268) = a;
+    void* spawned = actor;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(s + 0x58), spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores2_0

```diff
--- baseline
+++ stores2_0
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    *(void**)(actor + 0x268) = a;
+    void* spawned = actor;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores2_1

```diff
--- baseline
+++ stores2_1
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
-    void* level = *(void**)(s + 0x58);
+    
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    *(void**)(actor + 0x268) = a;
+    void* spawned = actor;
+    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(s + 0x58), spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores3_0

```diff
--- baseline
+++ stores3_0
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    void* spawned = actor;
+    *(void**)(actor + 0x268) = a;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores3_1

```diff
--- baseline
+++ stores3_1
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
-    void* level = *(void**)(s + 0x58);
+    
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    void* spawned = actor;
+    *(void**)(actor + 0x268) = a;
+    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(s + 0x58), spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores4_0

```diff
--- baseline
+++ stores4_0
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    void* spawned = actor;
+    *(void**)(actor + 0x268) = a;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores4_1

```diff
--- baseline
+++ stores4_1
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
-    void* level = *(void**)(s + 0x58);
+    
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    void* spawned = actor;
+    *(void**)(actor + 0x268) = a;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(s + 0x58), spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores5_0

```diff
--- baseline
+++ stores5_0
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    void* spawned = actor;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    *(void**)(actor + 0x268) = a;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

#### stores5_1

```diff
--- baseline
+++ stores5_1
@@ -7,14 +7,17 @@
 void fn_801936B4(void*, void*);
 
 void* fn_8019EC60(char* self, void* arg) {
-    register char* s asm("r29") = self;
-    register void* a asm("r28") = arg;
+    char* s = self;
+    void* a = arg;
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
-    void* level = *(void**)(s + 0x58);
+    
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    void* spawned = actor;
+    *(void**)(actor + 0x260) = &lbl_802B6CC0;
+    *(void**)(actor + 0x268) = a;
+    SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(s + 0x58), spawned, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

## fn_8019a1c0

Computing the adjustment through the descriptor preserves 51/56. Loading the callback directly from the vtable base removes an instruction and fails size 220/224. Explicit null-flag materialization did not restore the retail matrix.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor0_0 | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor0_1 | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor0_2 | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor1_0 | FAIL fn_8019A1C0 size 220/224 |

| descriptor1_1 | FAIL fn_8019A1C0 size 220/224 |

| descriptor1_2 | FAIL fn_8019A1C0 size 220/224 |

| descriptor2_0 | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor2_1 | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor2_2 | FAIL fn_8019A1C0 51/56 first@005c reloc=None/None |

| descriptor3_0 | FAIL fn_8019A1C0 size 220/224 |

| descriptor3_1 | FAIL fn_8019A1C0 size 220/224 |

| descriptor3_2 | FAIL fn_8019A1C0 size 220/224 |

### Current production source

```cpp
// NONMATCHING: 51/56 instructions (residual BB4 local-alloc r0/r11 swap and r7 subfic scratch)
extern "C" {
void* Player__6CLevelCFi(void* level, int index);
void* fn_800D00AC(void* player, int value);
void fn_800D5830(void* self, void* object, int a, float b, int c, int d);

typedef void (*Callback)(void*, int, int, int*, float*, int*, int*);

int fn_8019A1C0(void* self) {
    char* p = static_cast<char*>(self);
    int result = 0;
    void* player = Player__6CLevelCFi(*reinterpret_cast<void**>(p + 0x58), 0);
    if (player != 0) {
        char* obj = *reinterpret_cast<char**>(p + 0x144);
        int value = 0;
        if (obj != 0) {
            value = *reinterpret_cast<int*>(obj + 0);
        }

        void* sub = fn_800D00AC(player, value);
        if (sub != 0) {
            char* vtable =
                *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
            int a = 0;
            char* obj2 = *reinterpret_cast<char**>(p + 0x144);
            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
            char* descriptor = vtable + 0x288;
            int isNull = obj2 == 0;
            obj = obj2;
            void* adjThis = static_cast<char*>(player) + thisOffset;
            if (!isNull) {
                a = *reinterpret_cast<int*>(obj + 4);
            }
            int b = 0;
            obj = reinterpret_cast<char*>(b);
            if (!isNull) {
                b = *reinterpret_cast<int*>(obj2 + 0);
            }
            obj = reinterpret_cast<char*>(a);

            Callback callback =
                *reinterpret_cast<Callback*>(descriptor + 4);

            int out1;
            float out2;
            int out3;
            int out4;
            result = 1;
            callback(adjThis, a, b,
                     &out1, &out2, &out3, &out4);

            fn_800D5830(self, sub, out1, out2, out3, out4);
        }
    }
    return result;
}
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019a1c0.cpp"							      |	.file "fn_8019a1c0_baseline.cpp"

# 0x00000000..0x000000E0 | size: 0xE0						# 0x00000000..0x000000E0 | size: 0xE0
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0xE0							# .text:0x0 | size: 0xE0
.fn fn_8019A1C0, global								.fn fn_8019A1C0, global
/* 00000000 00000040  94 21 FF D8 */	stwu r1, -0x28(r1)		      |	/* 00000000 00000114  94 21 FF D8 */	stwu r1, -0x28(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000118  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 18 */	stmw r28, 0x18(r1)		      |	/* 00000008 0000011C  BF 81 00 18 */	stmw r28, 0x18(r1)
/* 0000000C 0000004C  90 01 00 2C */	stw r0, 0x2c(r1)		      |	/* 0000000C 00000120  90 01 00 2C */	stw r0, 0x2c(r1)
/* 00000010 00000050  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000010 00000124  7C 7E 1B 78 */	mr r30, r3
/* 00000014 00000054  38 80 00 00 */	li r4, 0x0			      |	/* 00000014 00000128  38 80 00 00 */	li r4, 0x0
/* 00000018 00000058  80 7E 00 58 */	lwz r3, 0x58(r30)		      |	/* 00000018 0000012C  80 7E 00 58 */	lwz r3, 0x58(r30)
/* 0000001C 0000005C  3B 80 00 00 */	li r28, 0x0			      |	/* 0000001C 00000130  3B 80 00 00 */	li r28, 0x0
/* 00000020 00000060  48 00 00 01 */	bl Player__6CLevelCFi		      |	/* 00000020 00000134  48 00 00 01 */	bl Player__6CLevelCFi
/* 00000024 00000064  7C 7F 1B 79 */	mr. r31, r3			      |	/* 00000024 00000138  7C 7F 1B 79 */	mr. r31, r3
/* 00000028 00000068  41 82 00 A0 */	beq .L_000000C8			      |	/* 00000028 0000013C  41 82 00 C8 */	beq .text+0xC8
/* 0000002C 0000006C  81 3E 01 44 */	lwz r9, 0x144(r30)		      |	/* 0000002C 00000140  81 3E 01 44 */	lwz r9, 0x144(r30)
/* 00000030 00000070  38 80 00 00 */	li r4, 0x0			      |	/* 00000030 00000144  38 80 00 00 */	li r4, 0x0
/* 00000034 00000074  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 00000034 00000148  2C 09 00 00 */	cmpwi r9, 0x0
/* 00000038 00000078  41 82 00 08 */	beq .L_00000040			      |	/* 00000038 0000014C  41 82 00 40 */	beq .L_00000078
/* 0000003C 0000007C  80 89 00 00 */	lwz r4, 0x0(r9)			      |	/* 0000003C 00000150  80 89 00 00 */	lwz r4, 0x0(r9)
.L_00000040:								      |	/* 00000040 00000154  7F E3 FB 78 */	mr r3, r31
/* 00000040 00000080  7F E3 FB 78 */	mr r3, r31			      |	/* 00000044 00000158  48 00 00 01 */	bl fn_800D00AC
/* 00000044 00000084  48 00 00 01 */	bl fn_800D00AC			      |	/* 00000048 0000015C  7C 7D 1B 79 */	mr. r29, r3
/* 00000048 00000088  7C 7D 1B 79 */	mr. r29, r3			      |	/* 0000004C 00000160  41 82 00 C8 */	beq .text+0xC8
/* 0000004C 0000008C  41 82 00 7C */	beq .L_000000C8			      |	/* 00000050 00000164  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000050 00000090  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 00000054 00000168  38 80 00 00 */	li r4, 0x0
/* 00000054 00000094  38 80 00 00 */	li r4, 0x0			      |	/* 00000058 0000016C  81 5E 01 44 */	lwz r10, 0x144(r30)
/* 00000058 00000098  81 5E 01 44 */	lwz r10, 0x144(r30)		      |	/* 0000005C 00000170  A8 09 02 88 */	lha r0, 0x288(r9)
/* 0000005C 0000009C  A9 69 02 88 */	lha r11, 0x288(r9)		      |	/* 00000060 00000174  39 09 02 88 */	addi r8, r9, 0x288
/* 00000060 000000A0  39 09 02 88 */	addi r8, r9, 0x288		      |	/* 00000064 00000178  21 2A 00 00 */	subfic r9, r10, 0x0
/* 00000064 000000A4  20 EA 00 00 */	subfic r7, r10, 0x0		      |	/* 00000068 0000017C  7D 69 51 14 */	adde r11, r9, r10
/* 00000068 000000A8  7C 07 51 14 */	adde r0, r7, r10		      |	/* 0000006C 00000180  7D 49 53 78 */	mr r9, r10
/* 0000006C 000000AC  7D 49 53 78 */	mr r9, r10			      |	/* 00000070 00000184  7C 7F 02 14 */	add r3, r31, r0
/* 00000070 000000B0  7C 7F 5A 14 */	add r3, r31, r11		      |	/* 00000074 00000188  2C 0B 00 00 */	cmpwi r11, 0x0
/* 00000074 000000B4  2C 00 00 00 */	cmpwi r0, 0x0			      |	.L_00000078:
/* 00000078 000000B8  40 82 00 08 */	bne .L_00000080			      |	/* 00000078 0000018C  40 82 00 80 */	bne .text+0x80
/* 0000007C 000000BC  80 89 00 04 */	lwz r4, 0x4(r9)			      |	/* 0000007C 00000190  80 89 00 04 */	lwz r4, 0x4(r9)
.L_00000080:								      |	/* 00000080 00000194  38 A0 00 00 */	li r5, 0x0
/* 00000080 000000C0  38 A0 00 00 */	li r5, 0x0			      |	/* 00000084 00000198  40 82 00 8C */	bne .text+0x8C
/* 00000084 000000C4  40 82 00 08 */	bne .L_0000008C			      |	/* 00000088 0000019C  80 AA 00 00 */	lwz r5, 0x0(r10)
/* 00000088 000000C8  80 AA 00 00 */	lwz r5, 0x0(r10)		      |	/* 0000008C 000001A0  80 08 00 04 */	lwz r0, 0x4(r8)
.L_0000008C:								      |	/* 00000090 000001A4  38 C1 00 08 */	addi r6, r1, 0x8
/* 0000008C 000000CC  80 08 00 04 */	lwz r0, 0x4(r8)			      |	/* 00000094 000001A8  38 E1 00 0C */	addi r7, r1, 0xc
/* 00000090 000000D0  38 C1 00 08 */	addi r6, r1, 0x8		      |	/* 00000098 000001AC  39 01 00 10 */	addi r8, r1, 0x10
/* 00000094 000000D4  38 E1 00 0C */	addi r7, r1, 0xc		      |	/* 0000009C 000001B0  39 21 00 14 */	addi r9, r1, 0x14
/* 00000098 000000D8  39 01 00 10 */	addi r8, r1, 0x10		      |	/* 000000A0 000001B4  7C 08 03 A6 */	mtlr r0
/* 0000009C 000000DC  39 21 00 14 */	addi r9, r1, 0x14		      |	/* 000000A4 000001B8  3B 80 00 01 */	li r28, 0x1
/* 000000A0 000000E0  7C 08 03 A6 */	mtlr r0				      |	/* 000000A8 000001BC  4E 80 00 21 */	blrl
/* 000000A4 000000E4  3B 80 00 01 */	li r28, 0x1			      |	/* 000000AC 000001C0  80 A1 00 08 */	lwz r5, 0x8(r1)
/* 000000A8 000000E8  4E 80 00 21 */	blrl				      |	/* 000000B0 000001C4  7F C3 F3 78 */	mr r3, r30
/* 000000AC 000000EC  80 A1 00 08 */	lwz r5, 0x8(r1)			      |	/* 000000B4 000001C8  C0 21 00 0C */	lfs f1, 0xc(r1)
/* 000000B0 000000F0  7F C3 F3 78 */	mr r3, r30			      |	/* 000000B8 000001CC  7F A4 EB 78 */	mr r4, r29
/* 000000B4 000000F4  C0 21 00 0C */	lfs f1, 0xc(r1)			      |	/* 000000BC 000001D0  80 C1 00 10 */	lwz r6, 0x10(r1)
/* 000000B8 000000F8  7F A4 EB 78 */	mr r4, r29			      |	/* 000000C0 000001D4  80 E1 00 14 */	lwz r7, 0x14(r1)
/* 000000BC 000000FC  80 C1 00 10 */	lwz r6, 0x10(r1)		      |	/* 000000C4 000001D8  48 00 00 01 */	bl fn_800D5830
/* 000000C0 00000100  80 E1 00 14 */	lwz r7, 0x14(r1)		      |	/* 000000C8 000001DC  7F 83 E3 78 */	mr r3, r28
/* 000000C4 00000104  48 00 00 01 */	bl fn_800D5830			      |	/* 000000CC 000001E0  80 01 00 2C */	lwz r0, 0x2c(r1)
.L_000000C8:								      |	/* 000000D0 000001E4  7C 08 03 A6 */	mtlr r0
/* 000000C8 00000108  7F 83 E3 78 */	mr r3, r28			      |	/* 000000D4 000001E8  BB 81 00 18 */	lmw r28, 0x18(r1)
/* 000000CC 0000010C  80 01 00 2C */	lwz r0, 0x2c(r1)		      |	/* 000000D8 000001EC  38 21 00 28 */	addi r1, r1, 0x28
/* 000000D0 00000110  7C 08 03 A6 */	mtlr r0				      |	/* 000000DC 000001F0  4E 80 00 20 */	blr
/* 000000D4 00000114  BB 81 00 18 */	lmw r28, 0x18(r1)		      <
/* 000000D8 00000118  38 21 00 28 */	addi r1, r1, 0x28		      <
/* 000000DC 0000011C  4E 80 00 20 */	blr				      <
.endfn fn_8019A1C0								.endfn fn_8019A1C0

```

### Tested source changes

#### descriptor0_0

```diff
--- baseline
+++ descriptor0_0
@@ -23,8 +23,8 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
+            int thisOffset = *reinterpret_cast<short*>(descriptor);
             int isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
```

#### descriptor0_1

```diff
--- baseline
+++ descriptor0_1
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            int thisOffset = *reinterpret_cast<short*>(descriptor);
+            bool isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
```

#### descriptor0_2

```diff
--- baseline
+++ descriptor0_2
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            int thisOffset = *reinterpret_cast<short*>(descriptor);
+            int isNull = 1; if (obj2) isNull = 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
```

#### descriptor1_0

```diff
--- baseline
+++ descriptor1_0
@@ -23,8 +23,8 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
+            int thisOffset = *reinterpret_cast<short*>(descriptor);
             int isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(vtable + 0x28c);
 
             int out1;
             float out2;
```

#### descriptor1_1

```diff
--- baseline
+++ descriptor1_1
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            int thisOffset = *reinterpret_cast<short*>(descriptor);
+            bool isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(vtable + 0x28c);
 
             int out1;
             float out2;
```

#### descriptor1_2

```diff
--- baseline
+++ descriptor1_2
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
-            int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
             char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            int thisOffset = *reinterpret_cast<short*>(descriptor);
+            int isNull = 1; if (obj2) isNull = 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(vtable + 0x28c);
 
             int out1;
             float out2;
```

#### descriptor2_0

```diff
--- baseline
+++ descriptor2_0
@@ -23,8 +23,8 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
+            char* descriptor = vtable + 0x288;
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
             int isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
```

#### descriptor2_1

```diff
--- baseline
+++ descriptor2_1
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
+            char* descriptor = vtable + 0x288;
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            bool isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
```

#### descriptor2_2

```diff
--- baseline
+++ descriptor2_2
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
+            char* descriptor = vtable + 0x288;
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            int isNull = 1; if (obj2) isNull = 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
```

#### descriptor3_0

```diff
--- baseline
+++ descriptor3_0
@@ -23,8 +23,8 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
+            char* descriptor = vtable + 0x288;
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
             int isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(vtable + 0x28c);
 
             int out1;
             float out2;
```

#### descriptor3_1

```diff
--- baseline
+++ descriptor3_1
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
+            char* descriptor = vtable + 0x288;
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            bool isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(vtable + 0x28c);
 
             int out1;
             float out2;
```

#### descriptor3_2

```diff
--- baseline
+++ descriptor3_2
@@ -23,9 +23,9 @@
                 *reinterpret_cast<char**>(static_cast<char*>(player) + 0x260);
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
+            char* descriptor = vtable + 0x288;
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            int isNull = 1; if (obj2) isNull = 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(vtable + 0x28c);
 
             int out1;
             float out2;
```

## fn_801a87bc

Splitting the firstTime initialization, commuting the product operands, naming the product, and taking the global handler address preserve 29/34. The read/call ordering is preserved.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float0 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float1 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float2 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float3 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float4 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float5 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float6 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

| float7 | FAIL fn_801A87BC 29/34 first@0024 reloc=None/None |

### Current production source

```cpp
// NONMATCHING: 29/34 instructions (size 136/136)
// BLOCKER: Closed class 4 (FPR f30/f31 allocation priority)

extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280350;
extern const float lbl_80280354;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float fn_801A87BC(void) {
    float stack_pad[4];
    (void)stack_pad;
    char *firstParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    if (*(float *)(firstParticle + 0x108) < lbl_80280350)
        UpdateEffectiveTime__9CParticleFv(firstParticle);

    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float firstTime = *(float *)(firstParticle + 0x108);

    if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
        UpdateEffectiveTime__9CParticleFv(secondParticle);
    }
    float secondTime = *(float *)(secondParticle + 0x108);

    return firstTime * secondTime * lbl_80280354;
}
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_801a87bc.cpp"							      |	.file "fn_801a87bc_baseline.cpp"

# 0x00000000..0x00000088 | size: 0x88						# 0x00000000..0x00000088 | size: 0x88
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x88							# .text:0x0 | size: 0x88
.fn fn_801A87BC, global								.fn fn_801A87BC, global
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 00000160  94 21 FF D0 */	stwu r1, -0x30(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000164  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB C1 00 20 */	stfd f30, 0x20(r1)		      |	/* 00000008 00000168  DB C1 00 20 */	stfd f30, 0x20(r1)
/* 0000000C 0000004C  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 0000000C 0000016C  DB E1 00 28 */	stfd f31, 0x28(r1)
/* 00000010 00000050  BF C1 00 18 */	stmw r30, 0x18(r1)		      |	/* 00000010 00000170  BF C1 00 18 */	stmw r30, 0x18(r1)
/* 00000014 00000054  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000014 00000174  90 01 00 34 */	stw r0, 0x34(r1)
/* 00000018 00000058  3F E0 00 00 */	lis r31, _m_pParticle__23CParticleFor |	/* 00000018 00000178  3F E0 00 00 */	lis r31, _m_pParticle__23CParticleFor
/* 0000001C 0000005C  3D 20 00 00 */	lis r9, lbl_80280350@ha		      |	/* 0000001C 0000017C  3D 20 00 00 */	lis r9, lbl_80280350@ha
/* 00000020 00000060  83 DF 00 00 */	lwz r30, _m_pParticle__23CParticleFor |	/* 00000020 00000180  83 DF 00 00 */	lwz r30, _m_pParticle__23CParticleFor
/* 00000024 00000064  C3 C9 00 00 */	lfs f30, lbl_80280350@l(r9)	      |	/* 00000024 00000184  C3 E9 00 00 */	lfs f31, lbl_80280350@l(r9)
/* 00000028 00000068  C0 1E 01 08 */	lfs f0, 0x108(r30)		      |	/* 00000028 00000188  C0 1E 01 08 */	lfs f0, 0x108(r30)
/* 0000002C 0000006C  FC 00 F0 00 */	fcmpu cr0, f0, f30		      |	/* 0000002C 0000018C  FC 00 F8 00 */	fcmpu cr0, f0, f31
/* 00000030 00000070  40 80 00 0C */	bge .L_0000003C			      |	/* 00000030 00000190  40 80 00 3C */	bge .L_0000006C
/* 00000034 00000074  7F C3 F3 78 */	mr r3, r30			      |	/* 00000034 00000194  7F C3 F3 78 */	mr r3, r30
/* 00000038 00000078  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv  |	/* 00000038 00000198  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv
.L_0000003C:								      |	/* 0000003C 0000019C  83 FF 00 00 */	lwz r31, _m_pParticle__23CParticleFor
/* 0000003C 0000007C  83 FF 00 00 */	lwz r31, _m_pParticle__23CParticleFor |	/* 00000040 000001A0  C3 DE 01 08 */	lfs f30, 0x108(r30)
/* 00000040 00000080  C3 FE 01 08 */	lfs f31, 0x108(r30)		      |	/* 00000044 000001A4  C0 1F 01 08 */	lfs f0, 0x108(r31)
/* 00000044 00000084  C0 1F 01 08 */	lfs f0, 0x108(r31)		      |	/* 00000048 000001A8  FC 00 F8 00 */	fcmpu cr0, f0, f31
/* 00000048 00000088  FC 00 F0 00 */	fcmpu cr0, f0, f30		      |	/* 0000004C 000001AC  40 80 00 58 */	bge .text+0x58
/* 0000004C 0000008C  40 80 00 0C */	bge .L_00000058			      |	/* 00000050 000001B0  7F E3 FB 78 */	mr r3, r31
/* 00000050 00000090  7F E3 FB 78 */	mr r3, r31			      |	/* 00000054 000001B4  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv
/* 00000054 00000094  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv  |	/* 00000058 000001B8  C0 3F 01 08 */	lfs f1, 0x108(r31)
.L_00000058:								      |	/* 0000005C 000001BC  3D 20 00 00 */	lis r9, lbl_80280354@ha
/* 00000058 00000098  C0 3F 01 08 */	lfs f1, 0x108(r31)		      |	/* 00000060 000001C0  C0 09 00 00 */	lfs f0, lbl_80280354@l(r9)
/* 0000005C 0000009C  3D 20 00 00 */	lis r9, lbl_80280354@ha		      |	/* 00000064 000001C4  EC 3E 00 72 */	fmuls f1, f30, f1
/* 00000060 000000A0  C0 09 00 00 */	lfs f0, lbl_80280354@l(r9)	      |	/* 00000068 000001C8  EC 21 00 32 */	fmuls f1, f1, f0
/* 00000064 000000A4  EC 3F 00 72 */	fmuls f1, f31, f1		      |	.L_0000006C:
/* 00000068 000000A8  EC 21 00 32 */	fmuls f1, f1, f0		      |	/* 0000006C 000001CC  80 01 00 34 */	lwz r0, 0x34(r1)
/* 0000006C 000000AC  80 01 00 34 */	lwz r0, 0x34(r1)		      |	/* 00000070 000001D0  7C 08 03 A6 */	mtlr r0
/* 00000070 000000B0  7C 08 03 A6 */	mtlr r0				      |	/* 00000074 000001D4  BB C1 00 18 */	lmw r30, 0x18(r1)
/* 00000074 000000B4  BB C1 00 18 */	lmw r30, 0x18(r1)		      |	/* 00000078 000001D8  CB C1 00 20 */	lfd f30, 0x20(r1)
/* 00000078 000000B8  CB C1 00 20 */	lfd f30, 0x20(r1)		      |	/* 0000007C 000001DC  CB E1 00 28 */	lfd f31, 0x28(r1)
/* 0000007C 000000BC  CB E1 00 28 */	lfd f31, 0x28(r1)		      |	/* 00000080 000001E0  38 21 00 30 */	addi r1, r1, 0x30
/* 00000080 000000C0  38 21 00 30 */	addi r1, r1, 0x30		      |	/* 00000084 000001E4  4E 80 00 20 */	blr
/* 00000084 000000C4  4E 80 00 20 */	blr				      <
.endfn fn_801A87BC								.endfn fn_801A87BC

```

### Tested source changes

#### float0

```diff
(identical source control)
```

#### float1

```diff
--- baseline
+++ float1
@@ -16,7 +16,7 @@
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
     char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
```

#### float2

```diff
--- baseline
+++ float2
@@ -23,6 +23,7 @@
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime * lbl_80280354;
+    float product = secondTime * firstTime;
+    return product * lbl_80280354;
 }
 }
```

#### float3

```diff
--- baseline
+++ float3
@@ -16,13 +16,14 @@
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
     char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime * lbl_80280354;
+    float product = secondTime * firstTime;
+    return product * lbl_80280354;
 }
 }
```

#### float4

```diff
--- baseline
+++ float4
@@ -15,7 +15,8 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280350)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
     float firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
```

#### float5

```diff
--- baseline
+++ float5
@@ -15,8 +15,9 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280350)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
```

#### float6

```diff
--- baseline
+++ float6
@@ -15,7 +15,8 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280350)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
     float firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
@@ -23,6 +24,7 @@
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime * lbl_80280354;
+    float product = secondTime * firstTime;
+    return product * lbl_80280354;
 }
 }
```

#### float7

```diff
--- baseline
+++ float7
@@ -15,14 +15,16 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280350)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280350) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime * lbl_80280354;
+    float product = secondTime * firstTime;
+    return product * lbl_80280354;
 }
 }
```

## fn_801a77a8

The same FPR experiments preserve 28/33. No new FPR allocation lever was established.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float0 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float1 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float2 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float3 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float4 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float5 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float6 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

| float7 | FAIL fn_801A77A8 28/33 first@0024 reloc=None/None |

### Current production source

```cpp
// NONMATCHING: 28/33 instructions (size 132/132)
// BLOCKER: Closed class 4 (FPR f30/f31 allocation priority)

extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280194;
extern const float lbl_80280198;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float fn_801A77A8(void) {
    float stack_pad[4];
    (void)stack_pad;
    char *firstParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    if (*(float *)(firstParticle + 0x108) < lbl_80280194)
        UpdateEffectiveTime__9CParticleFv(firstParticle);

    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float firstTime = *(float *)(firstParticle + 0x108);

    if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
        UpdateEffectiveTime__9CParticleFv(secondParticle);
    }
    float secondTime = *(float *)(secondParticle + 0x108);

    return firstTime * secondTime + lbl_80280198;
}
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_801a77a8.cpp"							      |	.file "fn_801a77a8_baseline.cpp"

# 0x00000000..0x00000084 | size: 0x84						# 0x00000000..0x00000084 | size: 0x84
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x84							# .text:0x0 | size: 0x84
.fn fn_801A77A8, global								.fn fn_801A77A8, global
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 00000160  94 21 FF D0 */	stwu r1, -0x30(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000164  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB C1 00 20 */	stfd f30, 0x20(r1)		      |	/* 00000008 00000168  DB C1 00 20 */	stfd f30, 0x20(r1)
/* 0000000C 0000004C  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 0000000C 0000016C  DB E1 00 28 */	stfd f31, 0x28(r1)
/* 00000010 00000050  BF C1 00 18 */	stmw r30, 0x18(r1)		      |	/* 00000010 00000170  BF C1 00 18 */	stmw r30, 0x18(r1)
/* 00000014 00000054  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000014 00000174  90 01 00 34 */	stw r0, 0x34(r1)
/* 00000018 00000058  3F C0 00 00 */	lis r30, _m_pParticle__23CParticleFor |	/* 00000018 00000178  3F C0 00 00 */	lis r30, _m_pParticle__23CParticleFor
/* 0000001C 0000005C  3D 20 00 00 */	lis r9, lbl_80280194@ha		      |	/* 0000001C 0000017C  3D 20 00 00 */	lis r9, lbl_80280194@ha
/* 00000020 00000060  83 FE 00 00 */	lwz r31, _m_pParticle__23CParticleFor |	/* 00000020 00000180  83 FE 00 00 */	lwz r31, _m_pParticle__23CParticleFor
/* 00000024 00000064  C3 C9 00 00 */	lfs f30, lbl_80280194@l(r9)	      |	/* 00000024 00000184  C3 E9 00 00 */	lfs f31, lbl_80280194@l(r9)
/* 00000028 00000068  C0 1F 01 08 */	lfs f0, 0x108(r31)		      |	/* 00000028 00000188  C0 1F 01 08 */	lfs f0, 0x108(r31)
/* 0000002C 0000006C  FC 00 F0 00 */	fcmpu cr0, f0, f30		      |	/* 0000002C 0000018C  FC 00 F8 00 */	fcmpu cr0, f0, f31
/* 00000030 00000070  40 80 00 0C */	bge .L_0000003C			      |	/* 00000030 00000190  40 80 00 3C */	bge .L_0000006C
/* 00000034 00000074  7F E3 FB 78 */	mr r3, r31			      |	/* 00000034 00000194  7F E3 FB 78 */	mr r3, r31
/* 00000038 00000078  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv  |	/* 00000038 00000198  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv
.L_0000003C:								      |	/* 0000003C 0000019C  83 DE 00 00 */	lwz r30, _m_pParticle__23CParticleFor
/* 0000003C 0000007C  83 DE 00 00 */	lwz r30, _m_pParticle__23CParticleFor |	/* 00000040 000001A0  C3 DF 01 08 */	lfs f30, 0x108(r31)
/* 00000040 00000080  C3 FF 01 08 */	lfs f31, 0x108(r31)		      |	/* 00000044 000001A4  C0 1E 01 08 */	lfs f0, 0x108(r30)
/* 00000044 00000084  C0 1E 01 08 */	lfs f0, 0x108(r30)		      |	/* 00000048 000001A8  FC 00 F8 00 */	fcmpu cr0, f0, f31
/* 00000048 00000088  FC 00 F0 00 */	fcmpu cr0, f0, f30		      |	/* 0000004C 000001AC  40 80 00 58 */	bge .text+0x58
/* 0000004C 0000008C  40 80 00 0C */	bge .L_00000058			      |	/* 00000050 000001B0  7F C3 F3 78 */	mr r3, r30
/* 00000050 00000090  7F C3 F3 78 */	mr r3, r30			      |	/* 00000054 000001B4  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv
/* 00000054 00000094  48 00 00 01 */	bl UpdateEffectiveTime__9CParticleFv  |	/* 00000058 000001B8  3D 20 00 00 */	lis r9, lbl_80280198@ha
.L_00000058:								      |	/* 0000005C 000001BC  C0 1E 01 08 */	lfs f0, 0x108(r30)
/* 00000058 00000098  3D 20 00 00 */	lis r9, lbl_80280198@ha		      |	/* 00000060 000001C0  C0 29 00 00 */	lfs f1, lbl_80280198@l(r9)
/* 0000005C 0000009C  C0 1E 01 08 */	lfs f0, 0x108(r30)		      |	/* 00000064 000001C4  EC 3E 08 3A */	fmadds f1, f30, f0, f1
/* 00000060 000000A0  C0 29 00 00 */	lfs f1, lbl_80280198@l(r9)	      |	/* 00000068 000001C8  80 01 00 34 */	lwz r0, 0x34(r1)
/* 00000064 000000A4  EC 3F 08 3A */	fmadds f1, f31, f0, f1		      |	.L_0000006C:
/* 00000068 000000A8  80 01 00 34 */	lwz r0, 0x34(r1)		      |	/* 0000006C 000001CC  7C 08 03 A6 */	mtlr r0
/* 0000006C 000000AC  7C 08 03 A6 */	mtlr r0				      |	/* 00000070 000001D0  BB C1 00 18 */	lmw r30, 0x18(r1)
/* 00000070 000000B0  BB C1 00 18 */	lmw r30, 0x18(r1)		      |	/* 00000074 000001D4  CB C1 00 20 */	lfd f30, 0x20(r1)
/* 00000074 000000B4  CB C1 00 20 */	lfd f30, 0x20(r1)		      |	/* 00000078 000001D8  CB E1 00 28 */	lfd f31, 0x28(r1)
/* 00000078 000000B8  CB E1 00 28 */	lfd f31, 0x28(r1)		      |	/* 0000007C 000001DC  38 21 00 30 */	addi r1, r1, 0x30
/* 0000007C 000000BC  38 21 00 30 */	addi r1, r1, 0x30		      |	/* 00000080 000001E0  4E 80 00 20 */	blr
/* 00000080 000000C0  4E 80 00 20 */	blr				      <
.endfn fn_801A77A8								.endfn fn_801A77A8

```

### Tested source changes

#### float0

```diff
(identical source control)
```

#### float1

```diff
--- baseline
+++ float1
@@ -16,7 +16,7 @@
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
     char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
```

#### float2

```diff
--- baseline
+++ float2
@@ -23,6 +23,7 @@
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime + lbl_80280198;
+    float product = secondTime * firstTime;
+    return product + lbl_80280198;
 }
 }
```

#### float3

```diff
--- baseline
+++ float3
@@ -16,13 +16,14 @@
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
     char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime + lbl_80280198;
+    float product = secondTime * firstTime;
+    return product + lbl_80280198;
 }
 }
```

#### float4

```diff
--- baseline
+++ float4
@@ -15,7 +15,8 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280194)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
     float firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
```

#### float5

```diff
--- baseline
+++ float5
@@ -15,8 +15,9 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280194)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
```

#### float6

```diff
--- baseline
+++ float6
@@ -15,7 +15,8 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280194)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
     float firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
@@ -23,6 +24,7 @@
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime + lbl_80280198;
+    float product = secondTime * firstTime;
+    return product + lbl_80280198;
 }
 }
```

#### float7

```diff
--- baseline
+++ float7
@@ -15,14 +15,16 @@
     if (*(float *)(firstParticle + 0x108) < lbl_80280194)
         UpdateEffectiveTime__9CParticleFv(firstParticle);
 
-    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
-    float firstTime = *(float *)(firstParticle + 0x108);
+    void** handler = &_m_pParticle__23CParticleFormulaHandler;
+    char *secondParticle = (char *)*handler;
+    float firstTime; firstTime = *(float *)(firstParticle + 0x108);
 
     if (*(float *)(secondParticle + 0x108) < lbl_80280194) {
         UpdateEffectiveTime__9CParticleFv(secondParticle);
     }
     float secondTime = *(float *)(secondParticle + 0x108);
 
-    return firstTime * secondTime + lbl_80280198;
+    float product = secondTime * firstTime;
+    return product + lbl_80280198;
 }
 }
```

## fn_801ad12c

The baseline is 260/264 bytes and also has a frame mismatch. Separating iterator declaration and assignment reaches 264 bytes but scores 43/66. It adds a return-buffer copy, changes saved registers, and retains the smaller frame. Unused two-float padding had no effect. Equal byte size is insufficient for promotion.

### Results

| Candidate | Strict verifier result |

| --- | --- |

| baseline | FAIL fn_801AD12C size 260/264 |

| iterator0 | FAIL fn_801AD12C size 260/264 |

| iterator1 | FAIL fn_801AD12C 43/66 first@0000 reloc=None/None |

| iterator2 | FAIL fn_801AD12C size 260/264 |

| iterator3 | FAIL fn_801AD12C 43/66 first@0000 reloc=None/None |

| iterator4 | FAIL fn_801AD12C size 260/264 |

| iterator5 | FAIL fn_801AD12C 43/66 first@0000 reloc=None/None |

| iterator6 | FAIL fn_801AD12C size 260/264 |

| iterator7 | FAIL fn_801AD12C 43/66 first@0000 reloc=None/None |

### Current production source

```cpp
// NONMATCHING: 260/264 instructions (+16 bytes)
// BLOCKER: register-matrix
// NOTES: - `fn_801ad12c` — 65/66 insns (260/264 B). Same single missing list-pointer `mr`. Class 4 register matrix.

struct MiniCamIterator { void* node; };

template <class T> static inline T vmax(T a, T b) {
    return (a < b) ? b : a;
}

extern "C" {
extern const float lbl_802810B8;

int list_size_safe(void* list);
MiniCamIterator fn_802545F8(void* list);
MiniCamIterator fn_80254608(void* list);
void* Info_safe(void* iterator);

float fn_801AD12C(char* self);
}

extern "C" float fn_801AD12C(char* self)
{
    void* list = self + 0x2F8;
    float result = lbl_802810B8;

    void* endList = list;
    if (list_size_safe(list) > 0)
    {
        MiniCamIterator it = fn_802545F8(list);
        void* endList = list;

        for (;;)
        {
            MiniCamIterator end = fn_80254608(endList);
            bool more = (it.node != end.node);
            if (!more)
                break;

            float* info = static_cast<float*>(Info_safe(&it));

            float v = info[0];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            v = info[1];
            if (v < lbl_802810B8)
                v = -v;
            result = (result >= v) ? result : v;

            it.node = *static_cast<void**>(it.node);
        }
    }

    return result;
}
```

### Retail versus freshly compiled baseline assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_801ad12c.cpp"							      |	.file "fn_801ad12c_baseline.cpp"

# 0x00000000..0x00000108 | size: 0x108					      |	# 0x00000000..0x00000104 | size: 0x104
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x108						      |	# .text:0x0 | size: 0x104
.fn fn_801AD12C, global								.fn fn_801AD12C, global
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 00000148  94 21 FF D8 */	stwu r1, -0x28(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 0000014C  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 00000008 00000150  DB E1 00 20 */	stfd f31, 0x20(r1)
/* 0000000C 0000004C  BF A1 00 1C */	stmw r29, 0x1c(r1)		      |	/* 0000000C 00000154  BF A1 00 14 */	stmw r29, 0x14(r1)
/* 00000010 00000050  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000010 00000158  90 01 00 2C */	stw r0, 0x2c(r1)
/* 00000014 00000054  3D 20 00 00 */	lis r9, lbl_802810B8@ha		      |	/* 00000014 0000015C  3D 20 00 00 */	lis r9, lbl_802810B8@ha
/* 00000018 00000058  3B E3 02 F8 */	addi r31, r3, 0x2f8		      |	/* 00000018 00000160  3B A3 02 F8 */	addi r29, r3, 0x2f8
/* 0000001C 0000005C  C3 E9 00 00 */	lfs f31, lbl_802810B8@l(r9)	      |	/* 0000001C 00000164  C3 E9 00 00 */	lfs f31, lbl_802810B8@l(r9)
/* 00000020 00000060  7F E3 FB 78 */	mr r3, r31			      |	/* 00000020 00000168  7F A3 EB 78 */	mr r3, r29
/* 00000024 00000064  48 00 00 01 */	bl "size__Q25x_std192list<Q25x_std72p |	/* 00000024 0000016C  48 00 00 01 */	bl list_size_safe
/* 00000028 00000068  2C 03 00 00 */	cmpwi r3, 0x0			      |	/* 00000028 00000170  2C 03 00 00 */	cmpwi r3, 0x0
/* 0000002C 0000006C  40 81 00 C0 */	ble .L_000000EC			      |	/* 0000002C 00000174  40 81 00 E8 */	ble .text+0xE8
/* 00000030 00000070  3B C1 00 08 */	addi r30, r1, 0x8		      |	/* 00000030 00000178  3B C1 00 08 */	addi r30, r1, 0x8
/* 00000034 00000074  7F E4 FB 78 */	mr r4, r31			      |	/* 00000034 0000017C  7F A4 EB 78 */	mr r4, r29
/* 00000038 00000078  7F C3 F3 78 */	mr r3, r30			      |	/* 00000038 00000180  7F C3 F3 78 */	mr r3, r30
/* 0000003C 0000007C  4C C6 31 82 */	crclr cr1eq			      |	/* 0000003C 00000184  4C C6 31 82 */	crclr cr1eq
/* 00000040 00000080  48 00 00 01 */	bl fn_802545F8			      |	/* 00000040 00000188  48 00 00 01 */	bl fn_802545F8
/* 00000044 00000084  7F FD FB 78 */	mr r29, r31			      |	/* 00000044 0000018C  3B E1 00 0C */	addi r31, r1, 0xc
/* 00000048 00000088  3B E1 00 0C */	addi r31, r1, 0xc		      |	/* 00000048 00000190  48 00 00 B8 */	b .L_00000100
/* 0000004C 0000008C  48 00 00 70 */	b .L_000000BC			      |	/* 0000004C 00000194  7F C3 F3 78 */	mr r3, r30
.L_00000050:								      |	/* 00000050 00000198  48 00 00 01 */	bl Info_safe
/* 00000050 00000090  7F C3 F3 78 */	mr r3, r30			      |	/* 00000054 0000019C  3D 20 00 00 */	lis r9, lbl_802810B8@ha
/* 00000054 00000094  48 00 00 01 */	bl "Info__70CActorInfoList<6CActor,Q2 |	/* 00000058 000001A0  C0 03 00 00 */	lfs f0, 0x0(r3)
/* 00000058 00000098  3D 20 00 00 */	lis r9, lbl_802810B8@ha		      |	/* 0000005C 000001A4  C1 89 00 00 */	lfs f12, lbl_802810B8@l(r9)
/* 0000005C 0000009C  C0 03 00 00 */	lfs f0, 0x0(r3)			      |	/* 00000060 000001A8  FC 00 60 00 */	fcmpu cr0, f0, f12
/* 00000060 000000A0  C1 89 00 00 */	lfs f12, lbl_802810B8@l(r9)	      |	/* 00000064 000001AC  40 80 00 6C */	bge .L_000000D0
/* 00000064 000000A4  FC 00 60 00 */	fcmpu cr0, f0, f12		      |	/* 00000068 000001B0  FC 00 00 50 */	fneg f0, f0
/* 00000068 000000A8  40 80 00 08 */	bge .L_00000070			      |	/* 0000006C 000001B4  FD A0 00 90 */	fmr f13, f0
/* 0000006C 000000AC  FC 00 00 50 */	fneg f0, f0			      |	/* 00000070 000001B8  FC 1F 00 00 */	fcmpu cr0, f31, f0
.L_00000070:								      |	/* 00000074 000001BC  4C 62 0B 82 */	cror un, eq, gt
/* 00000070 000000B0  FD A0 00 90 */	fmr f13, f0			      |	/* 00000078 000001C0  40 83 00 80 */	bns .L_000000F8
/* 00000074 000000B4  FC 1F 00 00 */	fcmpu cr0, f31, f0		      |	/* 0000007C 000001C4  FD A0 F8 90 */	fmr f13, f31
/* 00000078 000000B8  4C 62 0B 82 */	cror un, eq, gt			      |	/* 00000080 000001C8  C0 03 00 04 */	lfs f0, 0x4(r3)
/* 0000007C 000000BC  40 83 00 08 */	bns .L_00000084			      |	/* 00000084 000001CC  FF E0 68 90 */	fmr f31, f13
/* 00000080 000000C0  FD A0 F8 90 */	fmr f13, f31			      |	/* 00000088 000001D0  FC 00 60 00 */	fcmpu cr0, f0, f12
.L_00000084:								      |	/* 0000008C 000001D4  40 80 00 94 */	bge .text+0x94
/* 00000084 000000C4  C0 03 00 04 */	lfs f0, 0x4(r3)			      |	/* 00000090 000001D8  FC 00 00 50 */	fneg f0, f0
/* 00000088 000000C8  FF E0 68 90 */	fmr f31, f13			      |	/* 00000094 000001DC  FD A0 00 90 */	fmr f13, f0
/* 0000008C 000000CC  FC 00 60 00 */	fcmpu cr0, f0, f12		      |	/* 00000098 000001E0  FC 1F 00 00 */	fcmpu cr0, f31, f0
/* 00000090 000000D0  40 80 00 08 */	bge .L_00000098			      |	/* 0000009C 000001E4  4C 62 0B 82 */	cror un, eq, gt
/* 00000094 000000D4  FC 00 00 50 */	fneg f0, f0			      |	/* 000000A0 000001E8  40 83 00 A8 */	bns .text+0xA8
.L_00000098:								      |	/* 000000A4 000001EC  FD A0 F8 90 */	fmr f13, f31
/* 00000098 000000D8  FD A0 00 90 */	fmr f13, f0			      |	/* 000000A8 000001F0  81 21 00 08 */	lwz r9, 0x8(r1)
/* 0000009C 000000DC  FC 1F 00 00 */	fcmpu cr0, f31, f0		      |	/* 000000AC 000001F4  FF E0 68 90 */	fmr f31, f13
/* 000000A0 000000E0  4C 62 0B 82 */	cror un, eq, gt			      |	/* 000000B0 000001F8  80 09 00 00 */	lwz r0, 0x0(r9)
/* 000000A4 000000E4  40 83 00 08 */	bns .L_000000AC			      |	/* 000000B4 000001FC  90 01 00 08 */	stw r0, 0x8(r1)
/* 000000A8 000000E8  FD A0 F8 90 */	fmr f13, f31			      |	/* 000000B8 00000200  7F E3 FB 78 */	mr r3, r31
.L_000000AC:								      |	/* 000000BC 00000204  7F A4 EB 78 */	mr r4, r29
/* 000000AC 000000EC  81 21 00 08 */	lwz r9, 0x8(r1)			      |	/* 000000C0 00000208  4C C6 31 82 */	crclr cr1eq
/* 000000B0 000000F0  FF E0 68 90 */	fmr f31, f13			      |	/* 000000C4 0000020C  48 00 00 01 */	bl fn_80254608
/* 000000B4 000000F4  80 09 00 00 */	lwz r0, 0x0(r9)			      |	/* 000000C8 00000210  81 21 00 08 */	lwz r9, 0x8(r1)
/* 000000B8 000000F8  90 01 00 08 */	stw r0, 0x8(r1)			      |	/* 000000CC 00000214  39 60 00 01 */	li r11, 0x1
.L_000000BC:								      |	.L_000000D0:
/* 000000BC 000000FC  7F E3 FB 78 */	mr r3, r31			      |	/* 000000D0 00000218  80 01 00 0C */	lwz r0, 0xc(r1)
/* 000000C0 00000100  7F A4 EB 78 */	mr r4, r29			      |	/* 000000D4 0000021C  7C 09 00 00 */	cmpw r9, r0
/* 000000C4 00000104  4C C6 31 82 */	crclr cr1eq			      |	/* 000000D8 00000220  40 82 00 E0 */	bne .text+0xE0
/* 000000C8 00000108  48 00 00 01 */	bl fn_80254608			      |	/* 000000DC 00000224  39 60 00 00 */	li r11, 0x0
/* 000000CC 0000010C  81 21 00 08 */	lwz r9, 0x8(r1)			      |	/* 000000E0 00000228  2C 0B 00 00 */	cmpwi r11, 0x0
/* 000000D0 00000110  39 60 00 01 */	li r11, 0x1			      |	/* 000000E4 0000022C  40 82 00 4C */	bne .text+0x4C
/* 000000D4 00000114  80 01 00 0C */	lwz r0, 0xc(r1)			      |	/* 000000E8 00000230  FC 20 F8 90 */	fmr f1, f31
/* 000000D8 00000118  7C 09 00 00 */	cmpw r9, r0			      |	/* 000000EC 00000234  80 01 00 2C */	lwz r0, 0x2c(r1)
/* 000000DC 0000011C  40 82 00 08 */	bne .L_000000E4			      |	/* 000000F0 00000238  7C 08 03 A6 */	mtlr r0
/* 000000E0 00000120  39 60 00 00 */	li r11, 0x0			      |	/* 000000F4 0000023C  BB A1 00 14 */	lmw r29, 0x14(r1)
.L_000000E4:								      |	.L_000000F8:
/* 000000E4 00000124  2C 0B 00 00 */	cmpwi r11, 0x0			      |	/* 000000F8 00000240  CB E1 00 20 */	lfd f31, 0x20(r1)
/* 000000E8 00000128  40 82 FF 68 */	bne .L_00000050			      |	/* 000000FC 00000244  38 21 00 28 */	addi r1, r1, 0x28
.L_000000EC:								      |	.L_00000100:
/* 000000EC 0000012C  FC 20 F8 90 */	fmr f1, f31			      |	/* 00000100 00000248  4E 80 00 20 */	blr
/* 000000F0 00000130  80 01 00 34 */	lwz r0, 0x34(r1)		      <
/* 000000F4 00000134  7C 08 03 A6 */	mtlr r0				      <
/* 000000F8 00000138  BB A1 00 1C */	lmw r29, 0x1c(r1)		      <
/* 000000FC 0000013C  CB E1 00 28 */	lfd f31, 0x28(r1)		      <
/* 00000100 00000140  38 21 00 30 */	addi r1, r1, 0x30		      <
/* 00000104 00000144  4E 80 00 20 */	blr				      <
.endfn fn_801AD12C								.endfn fn_801AD12C

```

### Tested source changes

#### iterator0

```diff
--- baseline
+++ iterator0
@@ -28,7 +28,7 @@
     if (list_size_safe(list) > 0)
     {
         MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        void* endList = 0; endList = list;
 
         for (;;)
         {
```

#### iterator1

```diff
--- baseline
+++ iterator1
@@ -27,8 +27,8 @@
     void* endList = list;
     if (list_size_safe(list) > 0)
     {
-        MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        MiniCamIterator it; it = fn_802545F8(list);
+        void* endList = 0; endList = list;
 
         for (;;)
         {
```

#### iterator2

```diff
--- baseline
+++ iterator2
@@ -22,13 +22,14 @@
 extern "C" float fn_801AD12C(char* self)
 {
     void* list = self + 0x2F8;
+    float stack_pad[2]; (void)stack_pad;
     float result = lbl_802810B8;
 
     void* endList = list;
     if (list_size_safe(list) > 0)
     {
         MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        void* endList = 0; endList = list;
 
         for (;;)
         {
```

#### iterator3

```diff
--- baseline
+++ iterator3
@@ -22,13 +22,14 @@
 extern "C" float fn_801AD12C(char* self)
 {
     void* list = self + 0x2F8;
+    float stack_pad[2]; (void)stack_pad;
     float result = lbl_802810B8;
 
     void* endList = list;
     if (list_size_safe(list) > 0)
     {
-        MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        MiniCamIterator it; it = fn_802545F8(list);
+        void* endList = 0; endList = list;
 
         for (;;)
         {
```

#### iterator4

```diff
--- baseline
+++ iterator4
@@ -28,12 +28,12 @@
     if (list_size_safe(list) > 0)
     {
         MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        void* endList = 0; endList = list;
 
         for (;;)
         {
             MiniCamIterator end = fn_80254608(endList);
-            bool more = (it.node != end.node);
+            int more = (it.node != end.node);
             if (!more)
                 break;
 
```

#### iterator5

```diff
--- baseline
+++ iterator5
@@ -27,13 +27,13 @@
     void* endList = list;
     if (list_size_safe(list) > 0)
     {
-        MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        MiniCamIterator it; it = fn_802545F8(list);
+        void* endList = 0; endList = list;
 
         for (;;)
         {
             MiniCamIterator end = fn_80254608(endList);
-            bool more = (it.node != end.node);
+            int more = (it.node != end.node);
             if (!more)
                 break;
 
```

#### iterator6

```diff
--- baseline
+++ iterator6
@@ -22,18 +22,19 @@
 extern "C" float fn_801AD12C(char* self)
 {
     void* list = self + 0x2F8;
+    float stack_pad[2]; (void)stack_pad;
     float result = lbl_802810B8;
 
     void* endList = list;
     if (list_size_safe(list) > 0)
     {
         MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        void* endList = 0; endList = list;
 
         for (;;)
         {
             MiniCamIterator end = fn_80254608(endList);
-            bool more = (it.node != end.node);
+            int more = (it.node != end.node);
             if (!more)
                 break;
 
```

#### iterator7

```diff
--- baseline
+++ iterator7
@@ -22,18 +22,19 @@
 extern "C" float fn_801AD12C(char* self)
 {
     void* list = self + 0x2F8;
+    float stack_pad[2]; (void)stack_pad;
     float result = lbl_802810B8;
 
     void* endList = list;
     if (list_size_safe(list) > 0)
     {
-        MiniCamIterator it = fn_802545F8(list);
-        void* endList = list;
+        MiniCamIterator it; it = fn_802545F8(list);
+        void* endList = 0; endList = list;
 
         for (;;)
         {
             MiniCamIterator end = fn_80254608(endList);
-            bool more = (it.node != end.node);
+            int more = (it.node != end.node);
             if (!more)
                 break;
 
```

## Follow-up priorities

fn_801b49c8 still requires investigation of scheduler dependencies around the first virtual call. fn_8019ec60 has a localized three-instruction store/argument scheduling cycle. For fn_801ad12c, inspect iterator return-slot reuse and persistent list registers together with frame allocation. These are open hypotheses.
