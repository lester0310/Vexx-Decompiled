# fn_801b49c8 resumed search — 2026-11-19

A 60-second C++ permuter batch used stock ProDG -O2 -G0 with stack differences enabled. Production remains NonMatching at the previously verified 56/58.

```text
iteration 1608, 86 errors, score = 120
[fn_801B49C8] base score = 60
```

## Production source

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

## Assembly diff

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_801b49c8.cpp"								.file "fn_801b49c8.cpp"

# 0x00000000..0x000000E8 | size: 0xE8						# 0x00000000..0x000000E8 | size: 0xE8
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0xE8							# .text:0x0 | size: 0xE8
.fn fn_801B49C8, global								.fn fn_801B49C8, global
/* 00000000 00000040  94 21 FF F0 */	stwu r1, -0x10(r1)		      |	/* 00000000 0000010C  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000110  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  93 E1 00 0C */	stw r31, 0xc(r1)		      |	/* 00000008 00000114  93 E1 00 0C */	stw r31, 0xc(r1)
/* 0000000C 0000004C  90 01 00 14 */	stw r0, 0x14(r1)		      |	/* 0000000C 00000118  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000010 00000050  7C 7F 1B 78 */	mr r31, r3			      |	/* 00000010 0000011C  7C 7F 1B 78 */	mr r31, r3
/* 00000014 00000054  2C 05 00 08 */	cmpwi r5, 0x8			      |	/* 00000014 00000120  2C 05 00 08 */	cmpwi r5, 0x8
/* 00000018 00000058  40 82 00 AC */	bne .L_000000C4			      |	/* 00000018 00000124  40 82 00 C4 */	bne .L_000000DC
/* 0000001C 0000005C  80 7F 00 58 */	lwz r3, 0x58(r31)		      |	/* 0000001C 00000128  80 7F 00 58 */	lwz r3, 0x58(r31)
/* 00000020 00000060  38 80 00 00 */	li r4, 0x0			      |	/* 00000020 0000012C  38 80 00 00 */	li r4, 0x0
/* 00000024 00000064  48 00 00 01 */	bl Player__6CLevelCFi		      |	/* 00000024 00000130  48 00 00 01 */	bl Player__6CLevelCFi
/* 00000028 00000068  3D 20 00 00 */	lis r9, lbl_802A7C20@ha		      |	/* 00000028 00000134  3D 20 00 00 */	lis r9, lbl_802A7C20@ha
/* 0000002C 0000006C  3C 00 7F FF */	lis r0, 0x7fff			      |	/* 0000002C 00000138  3C 00 7F FF */	lis r0, 0x7fff
/* 00000030 00000070  80 C9 00 00 */	lwz r6, lbl_802A7C20@l(r9)	      |	/* 00000030 0000013C  80 C9 00 00 */	lwz r6, lbl_802A7C20@l(r9)
/* 00000034 00000074  60 00 FF FF */	ori r0, r0, 0xffff		      |	/* 00000034 00000140  60 00 FF FF */	ori r0, r0, 0xffff
/* 00000038 00000078  90 03 0A 5C */	stw r0, 0xa5c(r3)		      |	/* 00000038 00000144  90 03 0A 5C */	stw r0, 0xa5c(r3)
/* 0000003C 0000007C  38 80 00 06 */	li r4, 0x6			      |	/* 0000003C 00000148  7F E5 FB 78 */	mr r5, r31
/* 00000040 00000080  7F E5 FB 78 */	mr r5, r31			      |	/* 00000040 0000014C  38 80 00 06 */	li r4, 0x6
/* 00000044 00000084  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 00000044 00000150  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000048 00000088  80 09 00 6C */	lwz r0, 0x6c(r9)		      |	/* 00000048 00000154  80 09 00 6C */	lwz r0, 0x6c(r9)
/* 0000004C 0000008C  A8 69 00 68 */	lha r3, 0x68(r9)		      |	/* 0000004C 00000158  A8 69 00 68 */	lha r3, 0x68(r9)
/* 00000050 00000090  7C 08 03 A6 */	mtlr r0				      |	/* 00000050 0000015C  7C 08 03 A6 */	mtlr r0
/* 00000054 00000094  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 00000054 00000160  7C 7F 1A 14 */	add r3, r31, r3
/* 00000058 00000098  4E 80 00 21 */	blrl				      |	/* 00000058 00000164  4E 80 00 21 */	blrl
/* 0000005C 0000009C  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 0000005C 00000168  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000060 000000A0  80 09 03 A4 */	lwz r0, 0x3a4(r9)		      |	/* 00000060 0000016C  80 09 03 A4 */	lwz r0, 0x3a4(r9)
/* 00000064 000000A4  A8 69 03 A0 */	lha r3, 0x3a0(r9)		      |	/* 00000064 00000170  A8 69 03 A0 */	lha r3, 0x3a0(r9)
/* 00000068 000000A8  7C 08 03 A6 */	mtlr r0				      |	/* 00000068 00000174  7C 08 03 A6 */	mtlr r0
/* 0000006C 000000AC  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 0000006C 00000178  7C 7F 1A 14 */	add r3, r31, r3
/* 00000070 000000B0  4E 80 00 21 */	blrl				      |	/* 00000070 0000017C  4E 80 00 21 */	blrl
/* 00000074 000000B4  81 3F 01 44 */	lwz r9, 0x144(r31)		      |	/* 00000074 00000180  81 3F 01 44 */	lwz r9, 0x144(r31)
/* 00000078 000000B8  38 00 00 00 */	li r0, 0x0			      |	/* 00000078 00000184  38 00 00 00 */	li r0, 0x0
/* 0000007C 000000BC  90 1F 06 40 */	stw r0, 0x640(r31)		      |	/* 0000007C 00000188  90 1F 06 40 */	stw r0, 0x640(r31)
/* 00000080 000000C0  39 60 00 01 */	li r11, 0x1			      |	/* 00000080 0000018C  39 60 00 01 */	li r11, 0x1
/* 00000084 000000C4  90 1F 06 38 */	stw r0, 0x638(r31)		      |	/* 00000084 00000190  90 1F 06 38 */	stw r0, 0x638(r31)
/* 00000088 000000C8  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 00000088 00000194  2C 09 00 00 */	cmpwi r9, 0x0
/* 0000008C 000000CC  90 1F 06 34 */	stw r0, 0x634(r31)		      |	/* 0000008C 00000198  90 1F 06 34 */	stw r0, 0x634(r31)
/* 00000090 000000D0  40 82 00 08 */	bne .L_00000098			      |	/* 00000090 0000019C  40 82 00 98 */	bne .text+0x98
/* 00000094 000000D4  39 60 00 00 */	li r11, 0x0			      |	/* 00000094 000001A0  39 60 00 00 */	li r11, 0x0
.L_00000098:								      |	/* 00000098 000001A4  2C 0B 00 00 */	cmpwi r11, 0x0
/* 00000098 000000D8  2C 0B 00 00 */	cmpwi r11, 0x0			      |	/* 0000009C 000001A8  41 82 00 A4 */	beq .text+0xA4
/* 0000009C 000000DC  41 82 00 08 */	beq .L_000000A4			      |	/* 000000A0 000001AC  90 09 00 24 */	stw r0, 0x24(r9)
/* 000000A0 000000E0  90 09 00 24 */	stw r0, 0x24(r9)		      |	/* 000000A4 000001B0  81 3F 02 60 */	lwz r9, 0x260(r31)
.L_000000A4:								      |	/* 000000A8 000001B4  38 80 00 0D */	li r4, 0xd
/* 000000A4 000000E4  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 000000AC 000001B8  A8 69 02 60 */	lha r3, 0x260(r9)
/* 000000A8 000000E8  38 80 00 0D */	li r4, 0xd			      |	/* 000000B0 000001BC  80 09 02 64 */	lwz r0, 0x264(r9)
/* 000000AC 000000EC  A8 69 02 60 */	lha r3, 0x260(r9)		      |	/* 000000B4 000001C0  7C 7F 1A 14 */	add r3, r31, r3
/* 000000B0 000000F0  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 000000B8 000001C4  7C 08 03 A6 */	mtlr r0
/* 000000B4 000000F4  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 000000BC 000001C8  4E 80 00 21 */	blrl
/* 000000B8 000000F8  7C 08 03 A6 */	mtlr r0				      |	/* 000000C0 000001CC  48 00 00 D0 */	b .text+0xD0
/* 000000BC 000000FC  4E 80 00 21 */	blrl				      |	/* 000000C4 000001D0  7F E3 FB 78 */	mr r3, r31
/* 000000C0 00000100  48 00 00 10 */	b .L_000000D0			      |	/* 000000C8 000001D4  48 00 00 01 */	bl fn_800D3F30
.L_000000C4:								      |	/* 000000CC 000001D8  48 00 00 D4 */	b .text+0xD4
/* 000000C4 00000104  7F E3 FB 78 */	mr r3, r31			      |	/* 000000D0 000001DC  38 60 00 00 */	li r3, 0x0
/* 000000C8 00000108  48 00 00 01 */	bl fn_800D3F30			      |	/* 000000D4 000001E0  80 01 00 14 */	lwz r0, 0x14(r1)
/* 000000CC 0000010C  48 00 00 08 */	b .L_000000D4			      |	/* 000000D8 000001E4  7C 08 03 A6 */	mtlr r0
.L_000000D0:								      |	.L_000000DC:
/* 000000D0 00000110  38 60 00 00 */	li r3, 0x0			      |	/* 000000DC 000001E8  83 E1 00 0C */	lwz r31, 0xc(r1)
.L_000000D4:								      |	/* 000000E0 000001EC  38 21 00 10 */	addi r1, r1, 0x10
/* 000000D4 00000114  80 01 00 14 */	lwz r0, 0x14(r1)		      |	/* 000000E4 000001F0  4E 80 00 20 */	blr
/* 000000D8 00000118  7C 08 03 A6 */	mtlr r0				      <
/* 000000DC 0000011C  83 E1 00 0C */	lwz r31, 0xc(r1)		      <
/* 000000E0 00000120  38 21 00 10 */	addi r1, r1, 0x10		      <
/* 000000E4 00000124  4E 80 00 20 */	blr				      <
.endfn fn_801B49C8								.endfn fn_801B49C8
```

No candidate was applied during this batch.
