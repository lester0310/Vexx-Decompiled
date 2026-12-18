# Top-five near-match promotion work — 2026-11-29

Selected by descending dashboard fuzzy score among configure.py NonMatching units. Source objects were current and each baseline was checked with the strict verifier.

## Outcome

fn_8017fe1c promoted at 60/60, 240/240 bytes. asmcheck, full linked DOL SHA-1, report and dashboard gates passed. Follow-up work also promoted fn_8016cd20 at 174/174 and fn_80176ff4 at 68/68. player_shadow_energy and bosses_cmummyball remain open. The follow-up additionally promoted fn_80176224 at 92/92; see [additional promotion evidence](2026-11-29-additional-near-match-promotions.md).

| Unit | Starting strict result | Best tested result |
| --- | --- | --- |
| fn_8017fe1c | 58/60 | 60/60, Matching |
| player_shadow_energy | 80/89 | 81/89, saved in game source and remains NonMatching |
| fn_80176ff4 | 51/68 | 68/68, Matching in follow-up |
| fn_8016cd20 | 155/174 | 174/174, Matching in follow-up |
| bosses_cmummyball | 352/356 bytes | 352/356 bytes |

## Promoted source diff

```diff
--- baseline
+++ Matching
@@ -27,9 +27,9 @@
     unsigned int i = 0;
     while (i < ((Vec8*)(self + 0xA4C))->Size()) {
         Vec8* vec = (Vec8*)(self + 0xA4C);
-        (vec->begin + i)->timer += dt;
-        if ((vec->begin + i)->timer >= lbl_802A7A18) {
-            fn_802519C4(vec, vec->begin + i);
+        (*vec)[i].timer += dt;
+        if ((*vec)[i].timer >= lbl_802A7A18) {
+            fn_802519C4(vec, &(*vec)[i]);
         } else {
             i++;
         }
```

The already-present Vec8::operator[] expresses index-plus-begin. Using it consistently restores the two retail base/index add operand orders. A direct source spelling change to index-plus-begin alone did not reproduce the result.

## Candidate results

### fe1c-results.json

```text
 0 FAIL fn_8017FE1C 58/60 first@004c reloc=None/None
 1 OK fn_8017FE1C 60/60
 2 FAIL fn_8017FE1C 58/60 first@004c reloc=None/None
 3 FAIL fn_8017FE1C 58/60 first@004c reloc=None/None
 4 FAIL fn_8017FE1C 58/60 first@004c reloc=None/None
```

### sweep-results.json

```text
player_shadow_energy scale0 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy scale1 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy scale2 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy scale3 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy scale4 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy scale5 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy mul0 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy mul1 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy mul2 FAIL fn_80188468 80/89 first@0064 reloc=None/None
player_shadow_energy mul3 FAIL fn_80188468 80/89 first@0064 reloc=None/None
fn_80176ff4 pad0 FAIL fn_80176FF4 49/68 first@0000 reloc=None/None
fn_80176ff4 pad1 FAIL fn_80176FF4 57/68 first@0030 reloc=None/None
fn_80176ff4 pad2 FAIL fn_80176FF4 57/68 first@0030 reloc=None/None
bosses_cmummyball alias0 FAIL AdvanceBounceMode__Q26Bosses10CMummyBall size 352/356
bosses_cmummyball alias1 FAIL AdvanceBounceMode__Q26Bosses10CMummyBall size 352/356
bosses_cmummyball alias2 FAIL AdvanceBounceMode__Q26Bosses10CMummyBall size 352/356
bosses_cmummyball alias3 FAIL AdvanceBounceMode__Q26Bosses10CMummyBall size 352/356
bosses_cmummyball alias4 FAIL AdvanceBounceMode__Q26Bosses10CMummyBall size 352/356
bosses_cmummyball alias5 FAIL AdvanceBounceMode__Q26Bosses10CMummyBall size 352/356
fn_8016cd20 copy0 FAIL fn_8016CD20 size 704/696
fn_8016cd20 copy1 FAIL fn_8016CD20 size 704/696
```

### shadow-scope-results.json

```text
 1 FAIL fn_80188468 66/89 first@0018 reloc=None/None
 2 FAIL fn_80188468 68/89 first@0018 reloc=None/None
 3 FAIL fn_80188468 66/89 first@0018 reloc=None/None
 4 FAIL fn_80188468 68/89 first@0018 reloc=None/None
 5 FAIL fn_80188468 66/89 first@0018 reloc=None/None
 6 FAIL fn_80188468 68/89 first@0018 reloc=None/None
 7 FAIL fn_80188468 66/89 first@0018 reloc=None/None
 8 FAIL fn_80188468 66/89 first@0018 reloc=None/None
```

## fn_8017fe1c production source

```cpp

struct VecEntry {
    int id;
    float timer;
};

struct Vec8 {
    void* allocator;
    VecEntry* begin;
    VecEntry* end;

    inline unsigned int Size() const {
        return (unsigned int)(end - begin);
    }
    inline VecEntry& operator[](int i) {
        return *(i + begin);
    }
};

extern "C" {
extern float lbl_802A7A18;
void fn_802519C4(Vec8* vec, VecEntry* it);
int fn_8017FF0C(void* self, int id);

void fn_8017FE1C(char* self, float dt) {
    volatile char pad[8];
    unsigned int i = 0;
    while (i < ((Vec8*)(self + 0xA4C))->Size()) {
        Vec8* vec = (Vec8*)(self + 0xA4C);
        (*vec)[i].timer += dt;
        if ((*vec)[i].timer >= lbl_802A7A18) {
            fn_802519C4(vec, &(*vec)[i]);
        } else {
            i++;
        }
    }

    Vec8* vec2 = (Vec8*)(self + 0xA4C);
    if (vec2->Size() != 0) {
        if (fn_8017FF0C(self, vec2->begin[0].id) != 0) {
            fn_802519C4(vec2, vec2->begin);
        }
    }
}

}
```

### Retail versus production assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8017fe1c.cpp"								.file "fn_8017fe1c.cpp"

# 0x00000000..0x000000F0 | size: 0xF0						# 0x00000000..0x000000F0 | size: 0xF0
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0xF0							# .text:0x0 | size: 0xF0
.fn fn_8017FE1C, global								.fn fn_8017FE1C, global
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 00000108  94 21 FF D0 */	stwu r1, -0x30(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 0000010C  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 00000008 00000110  DB E1 00 28 */	stfd f31, 0x28(r1)
/* 0000000C 0000004C  BF 61 00 14 */	stmw r27, 0x14(r1)		      |	/* 0000000C 00000114  BF 61 00 14 */	stmw r27, 0x14(r1)
/* 00000010 00000050  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000010 00000118  90 01 00 34 */	stw r0, 0x34(r1)
/* 00000014 00000054  7C 7C 1B 78 */	mr r28, r3			      |	/* 00000014 0000011C  7C 7C 1B 78 */	mr r28, r3
/* 00000018 00000058  FF E0 08 90 */	fmr f31, f1			      |	/* 00000018 00000120  FF E0 08 90 */	fmr f31, f1
/* 0000001C 0000005C  38 7C 0A 4C */	addi r3, r28, 0xa4c		      |	/* 0000001C 00000124  38 7C 0A 4C */	addi r3, r28, 0xa4c
/* 00000020 00000060  3B A0 00 00 */	li r29, 0x0			      |	/* 00000020 00000128  3B A0 00 00 */	li r29, 0x0
/* 00000024 00000064  81 23 00 04 */	lwz r9, 0x4(r3)			      |	/* 00000024 0000012C  81 23 00 04 */	lwz r9, 0x4(r3)
/* 00000028 00000068  80 03 00 08 */	lwz r0, 0x8(r3)			      |	/* 00000028 00000130  80 03 00 08 */	lwz r0, 0x8(r3)
/* 0000002C 0000006C  7C 09 00 50 */	subf r0, r9, r0			      |	/* 0000002C 00000134  7C 09 00 50 */	subf r0, r9, r0
/* 00000030 00000070  54 09 E8 FF */	srwi. r9, r0, 3			      |	/* 00000030 00000138  54 09 E8 FF */	srwi. r9, r0, 3
/* 00000034 00000074  41 82 00 6C */	beq .L_000000A0			      |	/* 00000034 0000013C  41 82 00 A0 */	beq .L_000000D4
/* 00000038 00000078  7C 7F 1B 78 */	mr r31, r3			      |	/* 00000038 00000140  7C 7F 1B 78 */	mr r31, r3
/* 0000003C 0000007C  3F 60 00 00 */	lis r27, lbl_802A7A18@ha	      |	/* 0000003C 00000144  3F 60 00 00 */	lis r27, lbl_802A7A18@ha
/* 00000040 00000080  3B C0 00 00 */	li r30, 0x0			      |	/* 00000040 00000148  3B C0 00 00 */	li r30, 0x0
.L_00000044:								      |	/* 00000044 0000014C  81 3F 00 04 */	lwz r9, 0x4(r31)
/* 00000044 00000084  81 3F 00 04 */	lwz r9, 0x4(r31)		      |	/* 00000048 00000150  C1 BB 00 00 */	lfs f13, lbl_802A7A18@l(r27)
/* 00000048 00000088  C1 BB 00 00 */	lfs f13, lbl_802A7A18@l(r27)	      |	/* 0000004C 00000154  7D 29 F2 14 */	add r9, r9, r30
/* 0000004C 0000008C  7D 29 F2 14 */	add r9, r9, r30			      |	/* 00000050 00000158  C0 09 00 04 */	lfs f0, 0x4(r9)
/* 00000050 00000090  C0 09 00 04 */	lfs f0, 0x4(r9)			      |	/* 00000054 0000015C  EC 00 F8 2A */	fadds f0, f0, f31
/* 00000054 00000094  EC 00 F8 2A */	fadds f0, f0, f31		      |	/* 00000058 00000160  D0 09 00 04 */	stfs f0, 0x4(r9)
/* 00000058 00000098  D0 09 00 04 */	stfs f0, 0x4(r9)		      |	/* 0000005C 00000164  80 1F 00 04 */	lwz r0, 0x4(r31)
/* 0000005C 0000009C  80 1F 00 04 */	lwz r0, 0x4(r31)		      |	/* 00000060 00000168  7C 80 F2 14 */	add r4, r0, r30
/* 00000060 000000A0  7C 80 F2 14 */	add r4, r0, r30			      |	/* 00000064 0000016C  C0 04 00 04 */	lfs f0, 0x4(r4)
/* 00000064 000000A4  C0 04 00 04 */	lfs f0, 0x4(r4)			      |	/* 00000068 00000170  FC 00 68 00 */	fcmpu cr0, f0, f13
/* 00000068 000000A8  FC 00 68 00 */	fcmpu cr0, f0, f13		      |	/* 0000006C 00000174  4C 62 0B 82 */	cror un, eq, gt
/* 0000006C 000000AC  4C 62 0B 82 */	cror un, eq, gt			      |	/* 00000070 00000178  40 83 00 80 */	bns .text+0x80
/* 00000070 000000B0  40 83 00 10 */	bns .L_00000080			      |	/* 00000074 0000017C  7F E3 FB 78 */	mr r3, r31
/* 00000074 000000B4  7F E3 FB 78 */	mr r3, r31			      |	/* 00000078 00000180  48 00 00 01 */	bl fn_802519C4
/* 00000078 000000B8  48 00 00 01 */	bl fn_802519C4			      |	/* 0000007C 00000184  48 00 00 88 */	b .text+0x88
/* 0000007C 000000BC  48 00 00 0C */	b .L_00000088			      |	/* 00000080 00000188  3B DE 00 08 */	addi r30, r30, 0x8
.L_00000080:								      |	/* 00000084 0000018C  3B BD 00 01 */	addi r29, r29, 0x1
/* 00000080 000000C0  3B DE 00 08 */	addi r30, r30, 0x8		      |	/* 00000088 00000190  80 1F 00 08 */	lwz r0, 0x8(r31)
/* 00000084 000000C4  3B BD 00 01 */	addi r29, r29, 0x1		      |	/* 0000008C 00000194  81 3F 00 04 */	lwz r9, 0x4(r31)
.L_00000088:								      |	/* 00000090 00000198  7C 09 00 50 */	subf r0, r9, r0
/* 00000088 000000C8  80 1F 00 08 */	lwz r0, 0x8(r31)		      |	/* 00000094 0000019C  7C 00 1E 70 */	srawi r0, r0, 3
/* 0000008C 000000CC  81 3F 00 04 */	lwz r9, 0x4(r31)		      |	/* 00000098 000001A0  7C 1D 00 40 */	cmplw r29, r0
/* 00000090 000000D0  7C 09 00 50 */	subf r0, r9, r0			      |	/* 0000009C 000001A4  41 80 00 44 */	blt .L_000000E0
/* 00000094 000000D4  7C 00 1E 70 */	srawi r0, r0, 3			      |	/* 000000A0 000001A8  3B FC 0A 4C */	addi r31, r28, 0xa4c
/* 00000098 000000D8  7C 1D 00 40 */	cmplw r29, r0			      |	/* 000000A4 000001AC  80 9F 00 04 */	lwz r4, 0x4(r31)
/* 0000009C 000000DC  41 80 FF A8 */	blt .L_00000044			      |	/* 000000A8 000001B0  80 1F 00 08 */	lwz r0, 0x8(r31)
.L_000000A0:								      |	/* 000000AC 000001B4  7C 04 00 50 */	subf r0, r4, r0
/* 000000A0 000000E0  3B FC 0A 4C */	addi r31, r28, 0xa4c		      |	/* 000000B0 000001B8  54 09 E8 FF */	srwi. r9, r0, 3
/* 000000A4 000000E4  80 9F 00 04 */	lwz r4, 0x4(r31)		      |	/* 000000B4 000001BC  41 82 00 D8 */	beq .text+0xD8
/* 000000A8 000000E8  80 1F 00 08 */	lwz r0, 0x8(r31)		      |	/* 000000B8 000001C0  80 84 00 00 */	lwz r4, 0x0(r4)
/* 000000AC 000000EC  7C 04 00 50 */	subf r0, r4, r0			      |	/* 000000BC 000001C4  7F 83 E3 78 */	mr r3, r28
/* 000000B0 000000F0  54 09 E8 FF */	srwi. r9, r0, 3			      |	/* 000000C0 000001C8  48 00 00 01 */	bl fn_8017FF0C
/* 000000B4 000000F4  41 82 00 24 */	beq .L_000000D8			      |	/* 000000C4 000001CC  2C 03 00 00 */	cmpwi r3, 0x0
/* 000000B8 000000F8  80 84 00 00 */	lwz r4, 0x0(r4)			      |	/* 000000C8 000001D0  41 82 00 D8 */	beq .text+0xD8
/* 000000BC 000000FC  7F 83 E3 78 */	mr r3, r28			      |	/* 000000CC 000001D4  7F E3 FB 78 */	mr r3, r31
/* 000000C0 00000100  48 00 00 01 */	bl fn_8017FF0C			      |	/* 000000D0 000001D8  80 83 00 04 */	lwz r4, 0x4(r3)
/* 000000C4 00000104  2C 03 00 00 */	cmpwi r3, 0x0			      |	.L_000000D4:
/* 000000C8 00000108  41 82 00 10 */	beq .L_000000D8			      |	/* 000000D4 000001DC  48 00 00 01 */	bl fn_802519C4
/* 000000CC 0000010C  7F E3 FB 78 */	mr r3, r31			      |	/* 000000D8 000001E0  80 01 00 34 */	lwz r0, 0x34(r1)
/* 000000D0 00000110  80 83 00 04 */	lwz r4, 0x4(r3)			      |	/* 000000DC 000001E4  7C 08 03 A6 */	mtlr r0
/* 000000D4 00000114  48 00 00 01 */	bl fn_802519C4			      |	.L_000000E0:
.L_000000D8:								      |	/* 000000E0 000001E8  BB 61 00 14 */	lmw r27, 0x14(r1)
/* 000000D8 00000118  80 01 00 34 */	lwz r0, 0x34(r1)		      |	/* 000000E4 000001EC  CB E1 00 28 */	lfd f31, 0x28(r1)
/* 000000DC 0000011C  7C 08 03 A6 */	mtlr r0				      |	/* 000000E8 000001F0  38 21 00 30 */	addi r1, r1, 0x30
/* 000000E0 00000120  BB 61 00 14 */	lmw r27, 0x14(r1)		      |	/* 000000EC 000001F4  4E 80 00 20 */	blr
/* 000000E4 00000124  CB E1 00 28 */	lfd f31, 0x28(r1)		      <
/* 000000E8 00000128  38 21 00 30 */	addi r1, r1, 0x30		      <
/* 000000EC 0000012C  4E 80 00 20 */	blr				      <
.endfn fn_8017FE1C								.endfn fn_8017FE1C

```

## player_shadow_energy production source

```cpp
struct Vec3 {
    float x, y, z;
    inline Vec3& operator*=(float s) {
        float scaledX = x * s;
        float scaledY = y * s;
        float scaledZ = z * s;
        x = scaledX;
        y = scaledY;
        z = scaledZ;
        return *this;
    }
};

extern "C" {
extern const float lbl_8027C2C4; // 1.1f
extern const float lbl_8027C2C8; // 0.0f

int fn_801EF5C4(void* sub, Vec3* out, int idx);
int fn_801EBBF4(void* sub, int idx);
void fn_801EBA34(Vec3* out, void* sub, int idx);
float x_sqrt__Ff(float x);
void fn_801885CC(void* self, const Vec3* vec);

void fn_80188468(char* self) {
    struct {
        Vec3 v8;  // 8(r1)
        int pad0;
        Vec3 v24; // 24(r1)
        int pad1;
        Vec3 v40; // 40(r1)
        int pad2;
        Vec3 v56; // 56(r1)
        int pad3[2];
    } loc;

    float zero = lbl_8027C2C8;
    Vec3* pv8 = &loc.v8;
    void* sub = self + 0xF68;
    pv8->x = zero;
    pv8->y = zero;
    pv8->z = zero;

    if (fn_801EF5C4(sub, pv8, *(int*)(self + 0xA64)) != 0 &&
        fn_801EBBF4(sub, *(int*)(self + 0xA64)) != 0) {
        *pv8 *= lbl_8027C2C4;

        fn_801EBA34(&loc.v24, sub, *(int*)(self + 0xA64));
        loc.v40 = *(const Vec3*)(self + 0x48);
        loc.v24.y = zero;
        loc.v40.y = zero;

        loc.v56.x = loc.v24.x - loc.v40.x;
        loc.v56.y = zero;
        loc.v56.z = loc.v24.z - loc.v40.z;

        float dist = x_sqrt__Ff(loc.v56.x * loc.v56.x + zero + loc.v56.z * loc.v56.z);

        float val;
        if (*(int*)(self + 0xA64) == 0) {
            val = -loc.v8.x - dist;
            if (val < zero)
                val = zero;
            val = -val;
        } else {
            val = loc.v8.x - dist;
            if (val > zero)
                val = zero;
        }
        loc.v8.x = val;
        pv8->y = zero;
        pv8->z = zero;
    }

    fn_801885CC(self, &loc.v8);
}
}

```

### Retail versus production assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "player_shadow_energy.cpp"						.file "player_shadow_energy.cpp"

# 0x00000000..0x00000164 | size: 0x164						# 0x00000000..0x00000164 | size: 0x164
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x164							# .text:0x0 | size: 0x164
.fn fn_80188468, global								.fn fn_80188468, global
/* 00000000 00000040  94 21 FF 98 */	stwu r1, -0x68(r1)		      |	/* 00000000 00000180  94 21 FF 98 */	stwu r1, -0x68(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000184  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB E1 00 60 */	stfd f31, 0x60(r1)		      |	/* 00000008 00000188  DB E1 00 60 */	stfd f31, 0x60(r1)
/* 0000000C 0000004C  BF A1 00 54 */	stmw r29, 0x54(r1)		      |	/* 0000000C 0000018C  BF A1 00 54 */	stmw r29, 0x54(r1)
/* 00000010 00000050  90 01 00 6C */	stw r0, 0x6c(r1)		      |	/* 00000010 00000190  90 01 00 6C */	stw r0, 0x6c(r1)
/* 00000014 00000054  3D 20 00 00 */	lis r9, lbl_8027C2C8@ha		      |	/* 00000014 00000194  3D 20 00 00 */	lis r9, lbl_8027C2C8@ha
/* 00000018 00000058  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000018 00000198  7C 7D 1B 78 */	mr r29, r3
/* 0000001C 0000005C  C3 E9 00 00 */	lfs f31, lbl_8027C2C8@l(r9)	      |	/* 0000001C 0000019C  C3 E9 00 00 */	lfs f31, lbl_8027C2C8@l(r9)
/* 00000020 00000060  3B E1 00 08 */	addi r31, r1, 0x8		      |	/* 00000020 000001A0  3B E1 00 08 */	addi r31, r1, 0x8
/* 00000024 00000064  80 BD 0A 64 */	lwz r5, 0xa64(r29)		      |	/* 00000024 000001A4  80 BD 0A 64 */	lwz r5, 0xa64(r29)
/* 00000028 00000068  3B DD 0F 68 */	addi r30, r29, 0xf68		      |	/* 00000028 000001A8  3B DD 0F 68 */	addi r30, r29, 0xf68
/* 0000002C 0000006C  D3 E1 00 08 */	stfs f31, 0x8(r1)		      |	/* 0000002C 000001AC  D3 E1 00 08 */	stfs f31, 0x8(r1)
/* 00000030 00000070  7F C3 F3 78 */	mr r3, r30			      |	/* 00000030 000001B0  7F C3 F3 78 */	mr r3, r30
/* 00000034 00000074  D3 FF 00 04 */	stfs f31, 0x4(r31)		      |	/* 00000034 000001B4  D3 FF 00 04 */	stfs f31, 0x4(r31)
/* 00000038 00000078  7F E4 FB 78 */	mr r4, r31			      |	/* 00000038 000001B8  7F E4 FB 78 */	mr r4, r31
/* 0000003C 0000007C  D3 FF 00 08 */	stfs f31, 0x8(r31)		      |	/* 0000003C 000001BC  D3 FF 00 08 */	stfs f31, 0x8(r31)
/* 00000040 00000080  48 00 00 01 */	bl fn_801EF5C4			      |	/* 00000040 000001C0  48 00 00 01 */	bl fn_801EF5C4
/* 00000044 00000084  2C 03 00 00 */	cmpwi r3, 0x0			      |	/* 00000044 000001C4  2C 03 00 00 */	cmpwi r3, 0x0
/* 00000048 00000088  41 82 00 F8 */	beq .L_00000140			      |	/* 00000048 000001C8  41 82 01 40 */	beq .text+0x140
/* 0000004C 0000008C  80 9D 0A 64 */	lwz r4, 0xa64(r29)		      |	/* 0000004C 000001CC  80 9D 0A 64 */	lwz r4, 0xa64(r29)
/* 00000050 00000090  7F C3 F3 78 */	mr r3, r30			      |	/* 00000050 000001D0  7F C3 F3 78 */	mr r3, r30
/* 00000054 00000094  48 00 00 01 */	bl fn_801EBBF4			      |	/* 00000054 000001D4  48 00 00 01 */	bl fn_801EBBF4
/* 00000058 00000098  2C 03 00 00 */	cmpwi r3, 0x0			      |	/* 00000058 000001D8  2C 03 00 00 */	cmpwi r3, 0x0
/* 0000005C 0000009C  41 82 00 E4 */	beq .L_00000140			      |	/* 0000005C 000001DC  41 82 01 40 */	beq .text+0x140
/* 00000060 000000A0  3D 20 00 00 */	lis r9, lbl_8027C2C4@ha		      |	/* 00000060 000001E0  3D 20 00 00 */	lis r9, lbl_8027C2C4@ha
/* 00000064 000000A4  C0 01 00 08 */	lfs f0, 0x8(r1)			      |	/* 00000064 000001E4  C0 01 00 08 */	lfs f0, 0x8(r1)
/* 00000068 000000A8  C1 89 00 00 */	lfs f12, lbl_8027C2C4@l(r9)	      |	/* 00000068 000001E8  C1 89 00 00 */	lfs f12, lbl_8027C2C4@l(r9)
/* 0000006C 000000AC  7F C4 F3 78 */	mr r4, r30			      |	/* 0000006C 000001EC  7F C4 F3 78 */	mr r4, r30
/* 00000070 000000B0  80 BD 0A 64 */	lwz r5, 0xa64(r29)		      |	/* 00000070 000001F0  C1 7F 00 04 */	lfs f11, 0x4(r31)
/* 00000074 000000B4  38 61 00 18 */	addi r3, r1, 0x18		      |	/* 00000074 000001F4  38 61 00 18 */	addi r3, r1, 0x18
/* 00000078 000000B8  EC 00 03 32 */	fmuls f0, f0, f12		      |	/* 00000078 000001F8  C1 BF 00 08 */	lfs f13, 0x8(r31)
/* 0000007C 000000BC  D0 01 00 08 */	stfs f0, 0x8(r1)		      |	/* 0000007C 000001FC  EC 00 03 32 */	fmuls f0, f0, f12
/* 00000080 000000C0  C1 BF 00 04 */	lfs f13, 0x4(r31)		      |	/* 00000080 00000200  D0 01 00 08 */	stfs f0, 0x8(r1)
/* 00000084 000000C4  C0 1F 00 08 */	lfs f0, 0x8(r31)		      |	/* 00000084 00000204  ED 6B 03 32 */	fmuls f11, f11, f12
/* 00000088 000000C8  ED AD 03 32 */	fmuls f13, f13, f12		      |	/* 00000088 00000208  ED AD 03 32 */	fmuls f13, f13, f12
/* 0000008C 000000CC  EC 00 03 32 */	fmuls f0, f0, f12		      |	/* 0000008C 0000020C  80 BD 0A 64 */	lwz r5, 0xa64(r29)
/* 00000090 000000D0  D1 BF 00 04 */	stfs f13, 0x4(r31)		      |	/* 00000090 00000210  D1 7F 00 04 */	stfs f11, 0x4(r31)
/* 00000094 000000D4  D0 1F 00 08 */	stfs f0, 0x8(r31)		      |	/* 00000094 00000214  D1 BF 00 08 */	stfs f13, 0x8(r31)
/* 00000098 000000D8  48 00 00 01 */	bl fn_801EBA34			      |	/* 00000098 00000218  48 00 00 01 */	bl fn_801EBA34
/* 0000009C 000000DC  81 5D 00 48 */	lwz r10, 0x48(r29)		      |	/* 0000009C 0000021C  81 5D 00 48 */	lwz r10, 0x48(r29)
/* 000000A0 000000E0  39 3D 00 48 */	addi r9, r29, 0x48		      |	/* 000000A0 00000220  39 3D 00 48 */	addi r9, r29, 0x48
/* 000000A4 000000E4  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 000000A4 00000224  80 09 00 04 */	lwz r0, 0x4(r9)
/* 000000A8 000000E8  39 61 00 28 */	addi r11, r1, 0x28		      |	/* 000000A8 00000228  39 61 00 28 */	addi r11, r1, 0x28
/* 000000AC 000000EC  81 09 00 08 */	lwz r8, 0x8(r9)			      |	/* 000000AC 0000022C  81 09 00 08 */	lwz r8, 0x8(r9)
/* 000000B0 000000F0  91 41 00 28 */	stw r10, 0x28(r1)		      |	/* 000000B0 00000230  91 41 00 28 */	stw r10, 0x28(r1)
/* 000000B4 000000F4  90 0B 00 04 */	stw r0, 0x4(r11)		      |	/* 000000B4 00000234  90 0B 00 04 */	stw r0, 0x4(r11)
/* 000000B8 000000F8  91 0B 00 08 */	stw r8, 0x8(r11)		      |	/* 000000B8 00000238  91 0B 00 08 */	stw r8, 0x8(r11)
/* 000000BC 000000FC  D3 E1 00 1C */	stfs f31, 0x1c(r1)		      |	/* 000000BC 0000023C  D3 E1 00 1C */	stfs f31, 0x1c(r1)
/* 000000C0 00000100  C0 01 00 18 */	lfs f0, 0x18(r1)		      |	/* 000000C0 00000240  C0 01 00 18 */	lfs f0, 0x18(r1)
/* 000000C4 00000104  C1 81 00 28 */	lfs f12, 0x28(r1)		      |	/* 000000C4 00000244  C1 81 00 28 */	lfs f12, 0x28(r1)
/* 000000C8 00000108  C1 A1 00 20 */	lfs f13, 0x20(r1)		      |	/* 000000C8 00000248  C1 A1 00 20 */	lfs f13, 0x20(r1)
/* 000000CC 0000010C  C1 61 00 30 */	lfs f11, 0x30(r1)		      |	/* 000000CC 0000024C  C1 61 00 30 */	lfs f11, 0x30(r1)
/* 000000D0 00000110  EC 00 60 28 */	fsubs f0, f0, f12		      |	/* 000000D0 00000250  EC 00 60 28 */	fsubs f0, f0, f12
/* 000000D4 00000114  EC 20 F8 3A */	fmadds f1, f0, f0, f31		      |	/* 000000D4 00000254  EC 20 F8 3A */	fmadds f1, f0, f0, f31
/* 000000D8 00000118  D3 E1 00 2C */	stfs f31, 0x2c(r1)		      |	/* 000000D8 00000258  D3 E1 00 2C */	stfs f31, 0x2c(r1)
/* 000000DC 0000011C  ED AD 58 28 */	fsubs f13, f13, f11		      |	/* 000000DC 0000025C  ED AD 58 28 */	fsubs f13, f13, f11
/* 000000E0 00000120  D0 01 00 38 */	stfs f0, 0x38(r1)		      |	/* 000000E0 00000260  D0 01 00 38 */	stfs f0, 0x38(r1)
/* 000000E4 00000124  EC 2D 0B 7A */	fmadds f1, f13, f13, f1		      |	/* 000000E4 00000264  EC 2D 0B 7A */	fmadds f1, f13, f13, f1
/* 000000E8 00000128  D3 E1 00 3C */	stfs f31, 0x3c(r1)		      |	/* 000000E8 00000268  D3 E1 00 3C */	stfs f31, 0x3c(r1)
/* 000000EC 0000012C  D1 A1 00 40 */	stfs f13, 0x40(r1)		      |	/* 000000EC 0000026C  D1 A1 00 40 */	stfs f13, 0x40(r1)
/* 000000F0 00000130  48 00 00 01 */	bl x_sqrt__Ff			      |	/* 000000F0 00000270  48 00 00 01 */	bl x_sqrt__Ff
/* 000000F4 00000134  80 1D 0A 64 */	lwz r0, 0xa64(r29)		      |	/* 000000F4 00000274  80 1D 0A 64 */	lwz r0, 0xa64(r29)
/* 000000F8 00000138  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 000000F8 00000278  2C 00 00 00 */	cmpwi r0, 0x0
/* 000000FC 0000013C  40 82 00 24 */	bne .L_00000120			      |	/* 000000FC 0000027C  40 82 01 20 */	bne .text+0x120
/* 00000100 00000140  C0 01 00 08 */	lfs f0, 0x8(r1)			      |	/* 00000100 00000280  C0 01 00 08 */	lfs f0, 0x8(r1)
/* 00000104 00000144  FC 00 00 50 */	fneg f0, f0			      |	/* 00000104 00000284  FC 00 00 50 */	fneg f0, f0
/* 00000108 00000148  EC 00 08 28 */	fsubs f0, f0, f1		      |	/* 00000108 00000288  EC 00 08 28 */	fsubs f0, f0, f1
/* 0000010C 0000014C  FC 00 F8 00 */	fcmpu cr0, f0, f31		      |	/* 0000010C 0000028C  FC 00 F8 00 */	fcmpu cr0, f0, f31
/* 00000110 00000150  40 80 00 08 */	bge .L_00000118			      |	/* 00000110 00000290  40 80 01 18 */	bge .text+0x118
/* 00000114 00000154  FC 00 F8 90 */	fmr f0, f31			      |	/* 00000114 00000294  FC 00 F8 90 */	fmr f0, f31
.L_00000118:								      |	/* 00000118 00000298  FC 00 00 50 */	fneg f0, f0
/* 00000118 00000158  FC 00 00 50 */	fneg f0, f0			      |	/* 0000011C 0000029C  48 00 01 34 */	b .text+0x134
/* 0000011C 0000015C  48 00 00 18 */	b .L_00000134			      |	/* 00000120 000002A0  C0 01 00 08 */	lfs f0, 0x8(r1)
.L_00000120:								      |	/* 00000124 000002A4  EC 00 08 28 */	fsubs f0, f0, f1
/* 00000120 00000160  C0 01 00 08 */	lfs f0, 0x8(r1)			      |	/* 00000128 000002A8  FC 00 F8 00 */	fcmpu cr0, f0, f31
/* 00000124 00000164  EC 00 08 28 */	fsubs f0, f0, f1		      |	/* 0000012C 000002AC  40 81 01 34 */	ble .text+0x134
/* 00000128 00000168  FC 00 F8 00 */	fcmpu cr0, f0, f31		      |	/* 00000130 000002B0  FC 00 F8 90 */	fmr f0, f31
/* 0000012C 0000016C  40 81 00 08 */	ble .L_00000134			      |	/* 00000134 000002B4  D0 01 00 08 */	stfs f0, 0x8(r1)
/* 00000130 00000170  FC 00 F8 90 */	fmr f0, f31			      |	/* 00000138 000002B8  D3 FF 00 08 */	stfs f31, 0x8(r31)
.L_00000134:								      |	/* 0000013C 000002BC  D3 FF 00 04 */	stfs f31, 0x4(r31)
/* 00000134 00000174  D0 01 00 08 */	stfs f0, 0x8(r1)		      |	/* 00000140 000002C0  7F A3 EB 78 */	mr r3, r29
/* 00000138 00000178  D3 FF 00 08 */	stfs f31, 0x8(r31)		      |	/* 00000144 000002C4  38 81 00 08 */	addi r4, r1, 0x8
/* 0000013C 0000017C  D3 FF 00 04 */	stfs f31, 0x4(r31)		      |	/* 00000148 000002C8  48 00 00 01 */	bl fn_801885CC
.L_00000140:								      |	/* 0000014C 000002CC  80 01 00 6C */	lwz r0, 0x6c(r1)
/* 00000140 00000180  7F A3 EB 78 */	mr r3, r29			      |	/* 00000150 000002D0  7C 08 03 A6 */	mtlr r0
/* 00000144 00000184  38 81 00 08 */	addi r4, r1, 0x8		      |	/* 00000154 000002D4  BB A1 00 54 */	lmw r29, 0x54(r1)
/* 00000148 00000188  48 00 00 01 */	bl fn_801885CC			      |	/* 00000158 000002D8  CB E1 00 60 */	lfd f31, 0x60(r1)
/* 0000014C 0000018C  80 01 00 6C */	lwz r0, 0x6c(r1)		      |	/* 0000015C 000002DC  38 21 00 68 */	addi r1, r1, 0x68
/* 00000150 00000190  7C 08 03 A6 */	mtlr r0				      |	/* 00000160 000002E0  4E 80 00 20 */	blr
/* 00000154 00000194  BB A1 00 54 */	lmw r29, 0x54(r1)		      <
/* 00000158 00000198  CB E1 00 60 */	lfd f31, 0x60(r1)		      <
/* 0000015C 0000019C  38 21 00 68 */	addi r1, r1, 0x68		      <
/* 00000160 000001A0  4E 80 00 20 */	blr				      <
.endfn fn_80188468								.endfn fn_80188468

```

## fn_80176ff4 production source

```cpp

struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A510;
extern const float lbl_8027A514;

Vec3 FaceNormal__10CCollisionCFv(const void* col);

static inline bool HasFlag(const char* p, unsigned int mask) {
    return (*(const unsigned int*)(p + 0x34) & mask) != 0;
}

int fn_80176FF4(const char* self, const char* col) {
    int ret = 0;
    int ok = 0;
    unsigned int type = *(const unsigned int*)(col + 0x60);
    if (type >= 1 && type <= 2) {
        Vec3 normal = FaceNormal__10CCollisionCFv(col);
        if (normal.y > lbl_8027A510) {
            const char* obj = *(const char* const*)(col + 0x34);
            if (HasFlag(obj, 2) || HasFlag(obj, 0x100)) {
                ok = 1;
            }
        }
    }

    if (ok != 0) {
        Vec3 diff = *(const Vec3*)(col + 0x18);
        float zero = lbl_8027A510;
        diff.x -= *(const float*)(self + 0x48);
        diff.y = zero;
        diff.z -= *(const float*)(self + 0x50);
        if (diff.x * diff.x + zero + diff.z * diff.z < lbl_8027A514) {
            ret = 1;
        }
    }
    return ret;
}
}

```

### Retail versus production assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_80176ff4.cpp"								.file "fn_80176ff4.cpp"

# 0x00000000..0x00000110 | size: 0x110						# 0x00000000..0x00000110 | size: 0x110
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x110							# .text:0x0 | size: 0x110
.fn fn_80176FF4, global								.fn fn_80176FF4, global
/* 00000000 00000040  94 21 FF C8 */	stwu r1, -0x38(r1)		      |	/* 00000000 00000118  94 21 FF D8 */	stwu r1, -0x28(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 0000011C  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 28 */	stmw r28, 0x28(r1)		      |	/* 00000008 00000120  BF 81 00 18 */	stmw r28, 0x18(r1)
/* 0000000C 0000004C  90 01 00 3C */	stw r0, 0x3c(r1)		      |	/* 0000000C 00000124  90 01 00 2C */	stw r0, 0x2c(r1)
/* 00000010 00000050  7C 9F 23 78 */	mr r31, r4			      |	/* 00000010 00000128  7C 9F 23 78 */	mr r31, r4
/* 00000014 00000054  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000014 0000012C  7C 7E 1B 78 */	mr r30, r3
/* 00000018 00000058  81 3F 00 60 */	lwz r9, 0x60(r31)		      |	/* 00000018 00000130  81 3F 00 60 */	lwz r9, 0x60(r31)
/* 0000001C 0000005C  3B 80 00 00 */	li r28, 0x0			      |	/* 0000001C 00000134  3B 80 00 00 */	li r28, 0x0
/* 00000020 00000060  3B A0 00 00 */	li r29, 0x0			      |	/* 00000020 00000138  3B A0 00 00 */	li r29, 0x0
/* 00000024 00000064  39 29 FF FF */	subi r9, r9, 0x1		      |	/* 00000024 0000013C  39 29 FF FF */	subi r9, r9, 0x1
/* 00000028 00000068  28 09 00 01 */	cmplwi r9, 0x1			      |	/* 00000028 00000140  28 09 00 01 */	cmplwi r9, 0x1
/* 0000002C 0000006C  41 81 00 5C */	bgt .L_00000088			      |	/* 0000002C 00000144  41 81 00 88 */	bgt .L_000000B4
/* 00000030 00000070  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 00000030 00000148  38 61 00 08 */	addi r3, r1, 0x8
/* 00000034 00000074  48 00 00 01 */	bl FaceNormal__10CCollisionCFv	      |	/* 00000034 0000014C  48 00 00 01 */	bl FaceNormal__10CCollisionCFv
/* 00000038 00000078  3D 20 00 00 */	lis r9, lbl_8027A510@ha		      |	/* 00000038 00000150  3D 20 00 00 */	lis r9, lbl_8027A510@ha
/* 0000003C 0000007C  C1 A1 00 0C */	lfs f13, 0xc(r1)		      |	/* 0000003C 00000154  C1 A1 00 0C */	lfs f13, 0xc(r1)
/* 00000040 00000080  C0 09 00 00 */	lfs f0, lbl_8027A510@l(r9)	      |	/* 00000040 00000158  C0 09 00 00 */	lfs f0, lbl_8027A510@l(r9)
/* 00000044 00000084  FC 0D 00 00 */	fcmpu cr0, f13, f0		      |	/* 00000044 0000015C  FC 0D 00 00 */	fcmpu cr0, f13, f0
/* 00000048 00000088  40 81 00 40 */	ble .L_00000088			      |	/* 00000048 00000160  40 81 00 88 */	ble .L_000000D0
/* 0000004C 0000008C  81 3F 00 34 */	lwz r9, 0x34(r31)		      |	/* 0000004C 00000164  81 3F 00 34 */	lwz r9, 0x34(r31)
/* 00000050 00000090  39 60 00 01 */	li r11, 0x1			      |	/* 00000050 00000168  39 60 00 01 */	li r11, 0x1
/* 00000054 00000094  80 09 00 34 */	lwz r0, 0x34(r9)		      |	/* 00000054 0000016C  80 09 00 34 */	lwz r0, 0x34(r9)
/* 00000058 00000098  70 09 00 02 */	andi. r9, r0, 0x2		      |	/* 00000058 00000170  70 09 00 02 */	andi. r9, r0, 0x2
/* 0000005C 0000009C  40 82 00 08 */	bne .L_00000064			      |	/* 0000005C 00000174  40 82 00 64 */	bne .L_000000C0
/* 00000060 000000A0  39 60 00 00 */	li r11, 0x0			      |	/* 00000060 00000178  39 60 00 00 */	li r11, 0x0
.L_00000064:								      |	/* 00000064 0000017C  2C 0B 00 00 */	cmpwi r11, 0x0
/* 00000064 000000A4  2C 0B 00 00 */	cmpwi r11, 0x0			      |	/* 00000068 00000180  40 82 00 84 */	bne .L_000000EC
/* 00000068 000000A8  40 82 00 1C */	bne .L_00000084			      |	/* 0000006C 00000184  39 20 00 01 */	li r9, 0x1
/* 0000006C 000000AC  39 20 00 01 */	li r9, 0x1			      |	/* 00000070 00000188  70 0B 01 00 */	andi. r11, r0, 0x100
/* 00000070 000000B0  70 0B 01 00 */	andi. r11, r0, 0x100		      |	/* 00000074 0000018C  40 82 00 7C */	bne .L_000000F0
/* 00000074 000000B4  40 82 00 08 */	bne .L_0000007C			      |	/* 00000078 00000190  39 20 00 00 */	li r9, 0x0
/* 00000078 000000B8  39 20 00 00 */	li r9, 0x0			      |	/* 0000007C 00000194  2C 09 00 00 */	cmpwi r9, 0x0
.L_0000007C:								      |	/* 00000080 00000198  41 82 00 88 */	beq .L_00000108
/* 0000007C 000000BC  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 00000084 0000019C  3B A0 00 01 */	li r29, 0x1
/* 00000080 000000C0  41 82 00 08 */	beq .L_00000088			      |	/* 00000088 000001A0  2C 1D 00 00 */	cmpwi r29, 0x0
.L_00000084:								      |	/* 0000008C 000001A4  41 82 00 F8 */	beq .text+0xF8
/* 00000084 000000C4  3B A0 00 01 */	li r29, 0x1			      |	/* 00000090 000001A8  81 5F 00 18 */	lwz r10, 0x18(r31)
.L_00000088:								      |	/* 00000094 000001AC  39 3F 00 18 */	addi r9, r31, 0x18
/* 00000088 000000C8  2C 1D 00 00 */	cmpwi r29, 0x0			      |	/* 00000098 000001B0  81 09 00 08 */	lwz r8, 0x8(r9)
/* 0000008C 000000CC  41 82 00 6C */	beq .L_000000F8			      |	/* 0000009C 000001B4  39 61 00 08 */	addi r11, r1, 0x8
/* 00000090 000000D0  81 5F 00 18 */	lwz r10, 0x18(r31)		      |	/* 000000A0 000001B8  80 09 00 04 */	lwz r0, 0x4(r9)
/* 00000094 000000D4  39 3F 00 18 */	addi r9, r31, 0x18		      |	/* 000000A4 000001BC  3C E0 00 00 */	lis r7, lbl_8027A510@ha
/* 00000098 000000D8  81 09 00 08 */	lwz r8, 0x8(r9)			      |	/* 000000A8 000001C0  91 41 00 08 */	stw r10, 0x8(r1)
/* 0000009C 000000DC  39 61 00 18 */	addi r11, r1, 0x18		      |	/* 000000AC 000001C4  3D 20 00 00 */	lis r9, lbl_8027A514@ha
/* 000000A0 000000E0  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 000000B0 000001C8  91 0B 00 08 */	stw r8, 0x8(r11)
/* 000000A4 000000E4  3C E0 00 00 */	lis r7, lbl_8027A510@ha		      |	.L_000000B4:
/* 000000A8 000000E8  91 41 00 18 */	stw r10, 0x18(r1)		      |	/* 000000B4 000001CC  90 0B 00 04 */	stw r0, 0x4(r11)
/* 000000AC 000000EC  3D 20 00 00 */	lis r9, lbl_8027A514@ha		      |	/* 000000B8 000001D0  C1 27 00 00 */	lfs f9, lbl_8027A510@l(r7)
/* 000000B0 000000F0  91 0B 00 08 */	stw r8, 0x8(r11)		      |	/* 000000BC 000001D4  C1 9E 00 48 */	lfs f12, 0x48(r30)
/* 000000B4 000000F4  90 0B 00 04 */	stw r0, 0x4(r11)		      |	.L_000000C0:
/* 000000B8 000000F8  C1 27 00 00 */	lfs f9, lbl_8027A510@l(r7)	      |	/* 000000C0 000001D8  C0 01 00 08 */	lfs f0, 0x8(r1)
/* 000000BC 000000FC  C1 9E 00 48 */	lfs f12, 0x48(r30)		      |	/* 000000C4 000001DC  C1 7E 00 50 */	lfs f11, 0x50(r30)
/* 000000C0 00000100  C1 A1 00 18 */	lfs f13, 0x18(r1)		      |	/* 000000C8 000001E0  C1 A1 00 10 */	lfs f13, 0x10(r1)
/* 000000C4 00000104  C1 7E 00 50 */	lfs f11, 0x50(r30)		      |	/* 000000CC 000001E4  EC 00 60 28 */	fsubs f0, f0, f12
/* 000000C8 00000108  C0 01 00 20 */	lfs f0, 0x20(r1)		      |	.L_000000D0:
/* 000000CC 0000010C  ED AD 60 28 */	fsubs f13, f13, f12		      |	/* 000000D0 000001E8  ED 80 48 3A */	fmadds f12, f0, f0, f9
/* 000000D0 00000110  ED 8D 4B 7A */	fmadds f12, f13, f13, f9	      |	/* 000000D4 000001EC  C1 49 00 00 */	lfs f10, lbl_8027A514@l(r9)
/* 000000D4 00000114  C1 49 00 00 */	lfs f10, lbl_8027A514@l(r9)	      |	/* 000000D8 000001F0  ED AD 58 28 */	fsubs f13, f13, f11
/* 000000D8 00000118  EC 00 58 28 */	fsubs f0, f0, f11		      |	/* 000000DC 000001F4  D0 01 00 08 */	stfs f0, 0x8(r1)
/* 000000DC 0000011C  D1 A1 00 18 */	stfs f13, 0x18(r1)		      |	/* 000000E0 000001F8  ED 8D 63 7A */	fmadds f12, f13, f13, f12
/* 000000E0 00000120  ED 80 60 3A */	fmadds f12, f0, f0, f12		      |	/* 000000E4 000001FC  D1 21 00 0C */	stfs f9, 0xc(r1)
/* 000000E4 00000124  D0 01 00 20 */	stfs f0, 0x20(r1)		      |	/* 000000E8 00000200  FC 0C 50 00 */	fcmpu cr0, f12, f10
/* 000000E8 00000128  FC 0C 50 00 */	fcmpu cr0, f12, f10		      |	.L_000000EC:
/* 000000EC 0000012C  D1 21 00 1C */	stfs f9, 0x1c(r1)		      |	/* 000000EC 00000204  D1 A1 00 10 */	stfs f13, 0x10(r1)
/* 000000F0 00000130  40 80 00 08 */	bge .L_000000F8			      |	.L_000000F0:
/* 000000F4 00000134  3B 80 00 01 */	li r28, 0x1			      |	/* 000000F0 00000208  40 80 00 F8 */	bge .text+0xF8
.L_000000F8:								      |	/* 000000F4 0000020C  3B 80 00 01 */	li r28, 0x1
/* 000000F8 00000138  7F 83 E3 78 */	mr r3, r28			      |	/* 000000F8 00000210  7F 83 E3 78 */	mr r3, r28
/* 000000FC 0000013C  80 01 00 3C */	lwz r0, 0x3c(r1)		      |	/* 000000FC 00000214  80 01 00 2C */	lwz r0, 0x2c(r1)
/* 00000100 00000140  7C 08 03 A6 */	mtlr r0				      |	/* 00000100 00000218  7C 08 03 A6 */	mtlr r0
/* 00000104 00000144  BB 81 00 28 */	lmw r28, 0x28(r1)		      |	/* 00000104 0000021C  BB 81 00 18 */	lmw r28, 0x18(r1)
/* 00000108 00000148  38 21 00 38 */	addi r1, r1, 0x38		      |	.L_00000108:
/* 0000010C 0000014C  4E 80 00 20 */	blr				      |	/* 00000108 00000220  38 21 00 28 */	addi r1, r1, 0x28
									      >	/* 0000010C 00000224  4E 80 00 20 */	blr
.endfn fn_80176FF4								.endfn fn_80176FF4

```

## fn_8016cd20 production source

```cpp
// Vexx (GJXP51) - Span Area 1: fn_8016cd20
// Address: 0x8016CD20 - 0x8016CFD8 (size 0x2B8)
// Symbol: fn_8016CD20 (fn_8016CD20)

struct vector3 {
    float X, Y, Z;
};

struct quaternion {
    float X, Y, Z, W;
};

extern "C" {
    void fn_8016A064(void*, float);
    void fn_8017A820(void*, int);
    void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
    float x_ModAngle2__Ff(float);
    void fn_8016CABC(void*, float);
    void fn_801777D0(void*);
    void* fn_80182754(void*);
    int fn_800D2424(void*);
}

extern "C" void fn_8016CD20(void* self, float dt) {
    fn_8016A064(self, dt);

    if (*(int*)((char*)self + 2124) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    vector3 angles;
    volatile float pad[2];
    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
    } else {
        const int* s = (const int*)((char*)self + 264);
        ((int*)&angles)[0] = s[0];
        ((int*)&angles)[1] = s[1];
        ((int*)&angles)[2] = s[2];
    }

    *(float*)((char*)self + 3416) -= *(float*)((char*)self + 3412) - angles.Y;

    if (*(int*)((char*)self + 3456) == 0) {
        float rate1 = *(float*)((char*)self + 1244);
        if (*(float*)((char*)self + 1444) == 0.0f) {
            *(float*)((char*)self + 1436) = 0.0f;
        } else {
            *(float*)((char*)self + 1436) = rate1 * 0.017453292f * -*(float*)((char*)self + 1444) * dt;
        }
        *(float*)((char*)self + 3416) = x_ModAngle2__Ff(*(float*)((char*)self + 3416) + *(float*)((char*)self + 1436));

        float rate2 = *(float*)((char*)self + 1236);
        if (*(float*)((char*)self + 1448) == 0.0f) {
            *(float*)((char*)self + 1440) = 0.0f;
        } else {
            *(float*)((char*)self + 1440) = rate2 * 0.017453292f * *(float*)((char*)self + 1448) * dt;
        }
        *(float*)((char*)self + 3420) += *(float*)((char*)self + 1440);
    }

    float maxPitch = 1.4835298f;
    float minPitch = *(float*)((char*)self + 1232) * 0.017453292f;
    if (*(float*)((char*)self + 3420) > maxPitch) {
        *(float*)((char*)self + 3420) = maxPitch;
    } else if (*(float*)((char*)self + 3420) < minPitch) {
        *(float*)((char*)self + 3420) = minPitch;
    }

    fn_8016CABC(self, dt);
    fn_801777D0(self);

    if (*(int*)((char*)self + 3456) != 0) {
        if (*(int*)((char*)self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
        } else {
            const int* s = (const int*)((char*)self + 264);
            ((int*)&angles)[0] = s[0];
            ((int*)&angles)[1] = s[1];
            ((int*)&angles)[2] = s[2];
        }

        float angDiff = x_ModAngle2__Ff(*(float*)((char*)self + 3416) - angles.Y);
        if (angDiff < 0.0f) {
            angDiff = -angDiff;
        }
        if (angDiff < 0.017453292f) {
            char* vtbl = *(char**)((char*)self + 608);
            char* desc = vtbl + 608;
            char* adj = (char*)self + *(short*)desc;
            (*(void (**)(void*, int))(desc + 4))(adj, 1);
            return;
        }
    }

    if (*(int*)((char*)self + 244) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, (const quaternion*)((char*)self + 248));
    } else {
        const int* s = (const int*)((char*)self + 264);
        ((int*)&angles)[0] = s[0];
        ((int*)&angles)[1] = s[1];
        ((int*)&angles)[2] = s[2];
    }
    *(float*)((char*)self + 3412) = angles.Y;

    void* act = fn_80182754(self);
    *(int*)((char*)act + 1476) |= 64;

    int flag = 0;
    if (*(void**)((char*)self + 552) != 0 && fn_800D2424(self) != 0) {
        flag = 1;
    }

    if (flag == 0) {
        char* vtbl = *(char**)((char*)self + 608);
        char* desc = vtbl + 608;
        char* adj = (char*)self + *(short*)desc;
        (*(void (**)(void*, int))(desc + 4))(adj, 1);
    }
}

```

### Retail versus production assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8016cd20.cpp"								.file "fn_8016cd20.cpp"

# 0x00000000..0x000002B8 | size: 0x2B8						# 0x00000000..0x000002B8 | size: 0x2B8
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x2B8							# .text:0x0 | size: 0x2B8
.fn fn_8016CD20, global								.fn fn_8016CD20, global
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 000001C8  94 21 FF D0 */	stwu r1, -0x30(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 000001CC  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 00000008 000001D0  DB E1 00 28 */	stfd f31, 0x28(r1)
/* 0000000C 0000004C  BF C1 00 20 */	stmw r30, 0x20(r1)		      |	/* 0000000C 000001D4  BF C1 00 20 */	stmw r30, 0x20(r1)
/* 00000010 00000050  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000010 000001D8  90 01 00 34 */	stw r0, 0x34(r1)
/* 00000014 00000054  7C 7F 1B 78 */	mr r31, r3			      |	/* 00000014 000001DC  7C 7F 1B 78 */	mr r31, r3
/* 00000018 00000058  FF E0 08 90 */	fmr f31, f1			      |	/* 00000018 000001E0  FF E0 08 90 */	fmr f31, f1
/* 0000001C 0000005C  48 00 00 01 */	bl fn_8016A064			      |	/* 0000001C 000001E4  48 00 00 01 */	bl fn_8016A064
/* 00000020 00000060  80 1F 08 4C */	lwz r0, 0x84c(r31)		      |	/* 00000020 000001E8  80 1F 08 4C */	lwz r0, 0x84c(r31)
/* 00000024 00000064  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000024 000001EC  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000028 00000068  40 82 00 14 */	bne .L_0000003C			      |	/* 00000028 000001F0  40 82 00 3C */	bne .L_00000064
/* 0000002C 0000006C  7F E3 FB 78 */	mr r3, r31			      |	/* 0000002C 000001F4  7F E3 FB 78 */	mr r3, r31
/* 00000030 00000070  38 80 00 01 */	li r4, 0x1			      |	/* 00000030 000001F8  38 80 00 01 */	li r4, 0x1
/* 00000034 00000074  48 00 00 01 */	bl fn_8017A820			      |	/* 00000034 000001FC  48 00 00 01 */	bl fn_8017A820
/* 00000038 00000078  48 00 02 68 */	b .L_000002A0			      |	/* 00000038 00000200  48 00 02 A0 */	b .text+0x2A0
.L_0000003C:								      |	/* 0000003C 00000204  80 1F 00 F4 */	lwz r0, 0xf4(r31)
/* 0000003C 0000007C  80 1F 00 F4 */	lwz r0, 0xf4(r31)		      |	/* 00000040 00000208  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000040 00000080  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000044 0000020C  41 82 00 58 */	beq .L_0000009C
/* 00000044 00000084  41 82 00 14 */	beq .L_00000058			      |	/* 00000048 00000210  38 61 00 08 */	addi r3, r1, 0x8
/* 00000048 00000088  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 0000004C 00000214  38 9F 00 F8 */	addi r4, r31, 0xf8
/* 0000004C 0000008C  38 9F 00 F8 */	addi r4, r31, 0xf8		      |	/* 00000050 00000218  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1
/* 00000050 00000090  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1 |	/* 00000054 0000021C  48 00 00 74 */	b .L_000000C8
/* 00000054 00000094  48 00 00 20 */	b .L_00000074			      |	/* 00000058 00000220  39 3F 01 08 */	addi r9, r31, 0x108
.L_00000058:								      |	/* 0000005C 00000224  81 7F 01 08 */	lwz r11, 0x108(r31)
/* 00000058 00000098  39 3F 01 08 */	addi r9, r31, 0x108		      |	/* 00000060 00000228  81 49 00 08 */	lwz r10, 0x8(r9)
/* 0000005C 0000009C  81 7F 01 08 */	lwz r11, 0x108(r31)		      |	.L_00000064:
/* 00000060 000000A0  81 49 00 08 */	lwz r10, 0x8(r9)		      |	/* 00000064 0000022C  80 09 00 04 */	lwz r0, 0x4(r9)
/* 00000064 000000A4  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 00000068 00000230  91 61 00 08 */	stw r11, 0x8(r1)
/* 00000068 000000A8  91 61 00 08 */	stw r11, 0x8(r1)		      |	/* 0000006C 00000234  90 01 00 0C */	stw r0, 0xc(r1)
/* 0000006C 000000AC  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 00000070 00000238  91 41 00 10 */	stw r10, 0x10(r1)
/* 00000070 000000B0  91 41 00 10 */	stw r10, 0x10(r1)		      |	/* 00000074 0000023C  C1 81 00 0C */	lfs f12, 0xc(r1)
.L_00000074:								      |	/* 00000078 00000240  C1 BF 0D 54 */	lfs f13, 0xd54(r31)
/* 00000074 000000B4  C1 81 00 0C */	lfs f12, 0xc(r1)		      |	/* 0000007C 00000244  C0 1F 0D 58 */	lfs f0, 0xd58(r31)
/* 00000078 000000B8  C1 BF 0D 54 */	lfs f13, 0xd54(r31)		      |	/* 00000080 00000248  ED AD 60 28 */	fsubs f13, f13, f12
/* 0000007C 000000BC  C0 1F 0D 58 */	lfs f0, 0xd58(r31)		      |	/* 00000084 0000024C  80 1F 0D 80 */	lwz r0, 0xd80(r31)
/* 00000080 000000C0  ED AD 60 28 */	fsubs f13, f13, f12		      |	/* 00000088 00000250  EC 00 68 28 */	fsubs f0, f0, f13
/* 00000084 000000C4  80 1F 0D 80 */	lwz r0, 0xd80(r31)		      |	/* 0000008C 00000254  D0 1F 0D 58 */	stfs f0, 0xd58(r31)
/* 00000088 000000C8  EC 00 68 28 */	fsubs f0, f0, f13		      |	/* 00000090 00000258  2C 00 00 00 */	cmpwi r0, 0x0
/* 0000008C 000000CC  D0 1F 0D 58 */	stfs f0, 0xd58(r31)		      |	/* 00000094 0000025C  40 82 01 20 */	bne .L_000001B4
/* 00000090 000000D0  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000098 00000260  3D 20 00 00 */	lis r9, .rodata@ha
/* 00000094 000000D4  40 82 00 8C */	bne .L_00000120			      |	.L_0000009C:
/* 00000098 000000D8  3D 20 00 00 */	lis r9, lbl_8027A10C@ha		      |	/* 0000009C 00000264  C1 BF 05 A4 */	lfs f13, 0x5a4(r31)
/* 0000009C 000000DC  C1 BF 05 A4 */	lfs f13, 0x5a4(r31)		      |	/* 000000A0 00000268  C0 09 00 00 */	lfs f0, .rodata@l(r9)
/* 000000A0 000000E0  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)	      |	/* 000000A4 0000026C  C1 9F 04 DC */	lfs f12, 0x4dc(r31)
/* 000000A4 000000E4  C1 9F 04 DC */	lfs f12, 0x4dc(r31)		      |	/* 000000A8 00000270  FC 0D 00 00 */	fcmpu cr0, f13, f0
/* 000000A8 000000E8  FC 0D 00 00 */	fcmpu cr0, f13, f0		      |	/* 000000AC 00000274  41 82 00 C8 */	beq .L_00000174
/* 000000AC 000000EC  41 82 00 1C */	beq .L_000000C8			      |	/* 000000B0 00000278  3D 20 00 00 */	lis r9, .rodata+0x4@ha
/* 000000B0 000000F0  3D 20 00 00 */	lis r9, lbl_8027A110@ha		      |	/* 000000B4 0000027C  FD A0 68 50 */	fneg f13, f13
/* 000000B4 000000F4  FD A0 68 50 */	fneg f13, f13			      |	/* 000000B8 00000280  C0 09 00 04 */	lfs f0, .rodata+0x4@l(r9)
/* 000000B8 000000F8  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)	      |	/* 000000BC 00000284  EC 0C 00 32 */	fmuls f0, f12, f0
/* 000000BC 000000FC  EC 0C 00 32 */	fmuls f0, f12, f0		      |	/* 000000C0 00000288  EC 00 03 72 */	fmuls f0, f0, f13
/* 000000C0 00000100  EC 00 03 72 */	fmuls f0, f0, f13		      |	/* 000000C4 0000028C  EC 00 07 F2 */	fmuls f0, f0, f31
/* 000000C4 00000104  EC 00 07 F2 */	fmuls f0, f0, f31		      <
.L_000000C8:									.L_000000C8:
/* 000000C8 00000108  D0 1F 05 9C */	stfs f0, 0x59c(r31)		      |	/* 000000C8 00000290  D0 1F 05 9C */	stfs f0, 0x59c(r31)
/* 000000CC 0000010C  C0 1F 0D 58 */	lfs f0, 0xd58(r31)		      |	/* 000000CC 00000294  C0 1F 0D 58 */	lfs f0, 0xd58(r31)
/* 000000D0 00000110  C0 3F 05 9C */	lfs f1, 0x59c(r31)		      |	/* 000000D0 00000298  C0 3F 05 9C */	lfs f1, 0x59c(r31)
/* 000000D4 00000114  EC 20 08 2A */	fadds f1, f0, f1		      |	/* 000000D4 0000029C  EC 20 08 2A */	fadds f1, f0, f1
/* 000000D8 00000118  48 00 00 01 */	bl x_ModAngle2__Ff		      |	/* 000000D8 000002A0  48 00 00 01 */	bl x_ModAngle2__Ff
/* 000000DC 0000011C  D0 3F 0D 58 */	stfs f1, 0xd58(r31)		      |	/* 000000DC 000002A4  3D 20 00 00 */	lis r9, .rodata@ha
/* 000000E0 00000120  3D 20 00 00 */	lis r9, lbl_8027A10C@ha		      |	/* 000000E0 000002A8  C1 BF 05 A8 */	lfs f13, 0x5a8(r31)
/* 000000E4 00000124  C1 BF 05 A8 */	lfs f13, 0x5a8(r31)		      |	/* 000000E4 000002AC  C0 09 00 00 */	lfs f0, .rodata@l(r9)
/* 000000E8 00000128  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)	      |	/* 000000E8 000002B0  C1 9F 04 D4 */	lfs f12, 0x4d4(r31)
/* 000000EC 0000012C  C1 9F 04 D4 */	lfs f12, 0x4d4(r31)		      |	/* 000000EC 000002B4  D0 3F 0D 58 */	stfs f1, 0xd58(r31)
/* 000000F0 00000130  FC 0D 00 00 */	fcmpu cr0, f13, f0		      |	/* 000000F0 000002B8  FC 0D 00 00 */	fcmpu cr0, f13, f0
/* 000000F4 00000134  41 82 00 18 */	beq .L_0000010C			      |	/* 000000F4 000002BC  41 82 01 0C */	beq .L_00000200
/* 000000F8 00000138  3D 20 00 00 */	lis r9, lbl_8027A110@ha		      |	/* 000000F8 000002C0  3D 20 00 00 */	lis r9, .rodata+0x4@ha
/* 000000FC 0000013C  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)	      |	/* 000000FC 000002C4  C0 09 00 04 */	lfs f0, .rodata+0x4@l(r9)
/* 00000100 00000140  EC 0C 00 32 */	fmuls f0, f12, f0		      |	/* 00000100 000002C8  EC 0C 00 32 */	fmuls f0, f12, f0
/* 00000104 00000144  EC 00 03 72 */	fmuls f0, f0, f13		      |	/* 00000104 000002CC  EC 00 03 72 */	fmuls f0, f0, f13
/* 00000108 00000148  EC 00 07 F2 */	fmuls f0, f0, f31		      |	/* 00000108 000002D0  EC 00 07 F2 */	fmuls f0, f0, f31
.L_0000010C:								      |	/* 0000010C 000002D4  D0 1F 05 A0 */	stfs f0, 0x5a0(r31)
/* 0000010C 0000014C  D0 1F 05 A0 */	stfs f0, 0x5a0(r31)		      |	/* 00000110 000002D8  C0 1F 0D 5C */	lfs f0, 0xd5c(r31)
/* 00000110 00000150  C0 1F 0D 5C */	lfs f0, 0xd5c(r31)		      |	/* 00000114 000002DC  C1 BF 05 A0 */	lfs f13, 0x5a0(r31)
/* 00000114 00000154  C1 BF 05 A0 */	lfs f13, 0x5a0(r31)		      |	/* 00000118 000002E0  EC 00 68 2A */	fadds f0, f0, f13
/* 00000118 00000158  EC 00 68 2A */	fadds f0, f0, f13		      |	/* 0000011C 000002E4  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)
/* 0000011C 0000015C  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)		      |	/* 00000120 000002E8  3D 20 00 00 */	lis r9, .rodata+0x8@ha
.L_00000120:								      |	/* 00000124 000002EC  3D 60 00 00 */	lis r11, .rodata+0x4@ha
/* 00000120 00000160  3D 20 00 00 */	lis r9, lbl_8027A114@ha		      |	/* 00000128 000002F0  C1 69 00 08 */	lfs f11, .rodata+0x8@l(r9)
/* 00000124 00000164  3D 60 00 00 */	lis r11, lbl_8027A110@ha	      |	/* 0000012C 000002F4  C1 AB 00 04 */	lfs f13, .rodata+0x4@l(r11)
/* 00000128 00000168  C1 69 00 00 */	lfs f11, lbl_8027A114@l(r9)	      |	/* 00000130 000002F8  C0 1F 04 D0 */	lfs f0, 0x4d0(r31)
/* 0000012C 0000016C  C1 AB 00 00 */	lfs f13, lbl_8027A110@l(r11)	      |	/* 00000134 000002FC  C1 9F 0D 5C */	lfs f12, 0xd5c(r31)
/* 00000130 00000170  C0 1F 04 D0 */	lfs f0, 0x4d0(r31)		      |	/* 00000138 00000300  EC 00 03 72 */	fmuls f0, f0, f13
/* 00000134 00000174  C1 9F 0D 5C */	lfs f12, 0xd5c(r31)		      |	/* 0000013C 00000304  FC 0C 58 00 */	fcmpu cr0, f12, f11
/* 00000138 00000178  EC 00 03 72 */	fmuls f0, f0, f13		      |	/* 00000140 00000308  40 81 01 4C */	ble .L_0000028C
/* 0000013C 0000017C  FC 0C 58 00 */	fcmpu cr0, f12, f11		      |	/* 00000144 0000030C  D1 7F 0D 5C */	stfs f11, 0xd5c(r31)
/* 00000140 00000180  40 81 00 0C */	ble .L_0000014C			      |	/* 00000148 00000310  48 00 01 58 */	b .L_000002A0
/* 00000144 00000184  D1 7F 0D 5C */	stfs f11, 0xd5c(r31)		      |	/* 0000014C 00000314  FC 0C 00 00 */	fcmpu cr0, f12, f0
/* 00000148 00000188  48 00 00 10 */	b .L_00000158			      |	/* 00000150 00000318  40 80 01 58 */	bge .L_000002A8
.L_0000014C:								      |	/* 00000154 0000031C  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)
/* 0000014C 0000018C  FC 0C 00 00 */	fcmpu cr0, f12, f0		      |	/* 00000158 00000320  FC 20 F8 90 */	fmr f1, f31
/* 00000150 00000190  40 80 00 08 */	bge .L_00000158			      |	/* 0000015C 00000324  7F E3 FB 78 */	mr r3, r31
/* 00000154 00000194  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)		      |	/* 00000160 00000328  48 00 00 01 */	bl fn_8016CABC
.L_00000158:								      |	/* 00000164 0000032C  7F E3 FB 78 */	mr r3, r31
/* 00000158 00000198  FC 20 F8 90 */	fmr f1, f31			      |	/* 00000168 00000330  48 00 00 01 */	bl fn_801777D0
/* 0000015C 0000019C  7F E3 FB 78 */	mr r3, r31			      |	/* 0000016C 00000334  80 1F 0D 80 */	lwz r0, 0xd80(r31)
/* 00000160 000001A0  48 00 00 01 */	bl fn_8016CABC			      |	/* 00000170 00000338  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000164 000001A4  7F E3 FB 78 */	mr r3, r31			      |	.L_00000174:
/* 00000168 000001A8  48 00 00 01 */	bl fn_801777D0			      |	/* 00000174 0000033C  41 82 02 04 */	beq .text+0x204
/* 0000016C 000001AC  80 1F 0D 80 */	lwz r0, 0xd80(r31)		      |	/* 00000178 00000340  80 1F 00 F4 */	lwz r0, 0xf4(r31)
/* 00000170 000001B0  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 0000017C 00000344  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000174 000001B4  41 82 00 90 */	beq .L_00000204			      |	/* 00000180 00000348  41 82 01 94 */	beq .text+0x194
/* 00000178 000001B8  80 1F 00 F4 */	lwz r0, 0xf4(r31)		      |	/* 00000184 0000034C  38 61 00 08 */	addi r3, r1, 0x8
/* 0000017C 000001BC  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000188 00000350  38 9F 00 F8 */	addi r4, r31, 0xf8
/* 00000180 000001C0  41 82 00 14 */	beq .L_00000194			      |	/* 0000018C 00000354  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1
/* 00000184 000001C4  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 00000190 00000358  48 00 01 B0 */	b .text+0x1B0
/* 00000188 000001C8  38 9F 00 F8 */	addi r4, r31, 0xf8		      |	/* 00000194 0000035C  39 3F 01 08 */	addi r9, r31, 0x108
/* 0000018C 000001CC  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1 |	/* 00000198 00000360  81 7F 01 08 */	lwz r11, 0x108(r31)
/* 00000190 000001D0  48 00 00 20 */	b .L_000001B0			      |	/* 0000019C 00000364  81 49 00 08 */	lwz r10, 0x8(r9)
.L_00000194:								      |	/* 000001A0 00000368  80 09 00 04 */	lwz r0, 0x4(r9)
/* 00000194 000001D4  39 3F 01 08 */	addi r9, r31, 0x108		      |	/* 000001A4 0000036C  91 61 00 08 */	stw r11, 0x8(r1)
/* 00000198 000001D8  81 7F 01 08 */	lwz r11, 0x108(r31)		      |	/* 000001A8 00000370  90 01 00 0C */	stw r0, 0xc(r1)
/* 0000019C 000001DC  81 49 00 08 */	lwz r10, 0x8(r9)		      |	/* 000001AC 00000374  91 41 00 10 */	stw r10, 0x10(r1)
/* 000001A0 000001E0  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 000001B0 00000378  C0 1F 0D 58 */	lfs f0, 0xd58(r31)
/* 000001A4 000001E4  91 61 00 08 */	stw r11, 0x8(r1)		      |	.L_000001B4:
/* 000001A8 000001E8  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 000001B4 0000037C  C0 21 00 0C */	lfs f1, 0xc(r1)
/* 000001AC 000001EC  91 41 00 10 */	stw r10, 0x10(r1)		      |	/* 000001B8 00000380  EC 20 08 28 */	fsubs f1, f0, f1
.L_000001B0:								      |	/* 000001BC 00000384  48 00 00 01 */	bl x_ModAngle2__Ff
/* 000001B0 000001F0  C0 1F 0D 58 */	lfs f0, 0xd58(r31)		      |	/* 000001C0 00000388  3D 20 00 00 */	lis r9, .rodata@ha
/* 000001B4 000001F4  C0 21 00 0C */	lfs f1, 0xc(r1)			      |	/* 000001C4 0000038C  C0 09 00 00 */	lfs f0, .rodata@l(r9)
/* 000001B8 000001F8  EC 20 08 28 */	fsubs f1, f0, f1		      |	/* 000001C8 00000390  FC 01 00 00 */	fcmpu cr0, f1, f0
/* 000001BC 000001FC  48 00 00 01 */	bl x_ModAngle2__Ff		      |	/* 000001CC 00000394  40 80 01 D4 */	bge .text+0x1D4
/* 000001C0 00000200  3D 20 00 00 */	lis r9, lbl_8027A10C@ha		      |	/* 000001D0 00000398  FC 20 08 50 */	fneg f1, f1
/* 000001C4 00000204  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)	      |	/* 000001D4 0000039C  3D 20 00 00 */	lis r9, .rodata+0x4@ha
/* 000001C8 00000208  FC 01 00 00 */	fcmpu cr0, f1, f0		      |	/* 000001D8 000003A0  C0 09 00 04 */	lfs f0, .rodata+0x4@l(r9)
/* 000001CC 0000020C  40 80 00 08 */	bge .L_000001D4			      |	/* 000001DC 000003A4  FC 01 00 00 */	fcmpu cr0, f1, f0
/* 000001D0 00000210  FC 20 08 50 */	fneg f1, f1			      |	/* 000001E0 000003A8  40 80 02 04 */	bge .text+0x204
.L_000001D4:								      |	/* 000001E4 000003AC  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 000001D4 00000214  3D 20 00 00 */	lis r9, lbl_8027A110@ha		      |	/* 000001E8 000003B0  38 80 00 01 */	li r4, 0x1
/* 000001D8 00000218  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)	      |	/* 000001EC 000003B4  A8 69 02 60 */	lha r3, 0x260(r9)
/* 000001DC 0000021C  FC 01 00 00 */	fcmpu cr0, f1, f0		      |	/* 000001F0 000003B8  80 09 02 64 */	lwz r0, 0x264(r9)
/* 000001E0 00000220  40 80 00 24 */	bge .L_00000204			      |	/* 000001F4 000003BC  7C 7F 1A 14 */	add r3, r31, r3
/* 000001E4 00000224  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 000001F8 000003C0  7C 08 03 A6 */	mtlr r0
/* 000001E8 00000228  38 80 00 01 */	li r4, 0x1			      |	/* 000001FC 000003C4  4E 80 00 21 */	blrl
/* 000001EC 0000022C  A8 69 02 60 */	lha r3, 0x260(r9)		      |	.L_00000200:
/* 000001F0 00000230  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 00000200 000003C8  48 00 02 A0 */	b .text+0x2A0
/* 000001F4 00000234  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 00000204 000003CC  80 1F 00 F4 */	lwz r0, 0xf4(r31)
/* 000001F8 00000238  7C 08 03 A6 */	mtlr r0				      |	/* 00000208 000003D0  2C 00 00 00 */	cmpwi r0, 0x0
/* 000001FC 0000023C  4E 80 00 21 */	blrl				      |	/* 0000020C 000003D4  41 82 02 20 */	beq .text+0x220
/* 00000200 00000240  48 00 00 A0 */	b .L_000002A0			      |	/* 00000210 000003D8  38 61 00 08 */	addi r3, r1, 0x8
.L_00000204:								      |	/* 00000214 000003DC  38 9F 00 F8 */	addi r4, r31, 0xf8
/* 00000204 00000244  80 1F 00 F4 */	lwz r0, 0xf4(r31)		      |	/* 00000218 000003E0  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1
/* 00000208 00000248  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 0000021C 000003E4  48 00 02 3C */	b .text+0x23C
/* 0000020C 0000024C  41 82 00 14 */	beq .L_00000220			      |	/* 00000220 000003E8  39 3F 01 08 */	addi r9, r31, 0x108
/* 00000210 00000250  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 00000224 000003EC  81 7F 01 08 */	lwz r11, 0x108(r31)
/* 00000214 00000254  38 9F 00 F8 */	addi r4, r31, 0xf8		      |	/* 00000228 000003F0  81 49 00 08 */	lwz r10, 0x8(r9)
/* 00000218 00000258  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1 |	/* 0000022C 000003F4  80 09 00 04 */	lwz r0, 0x4(r9)
/* 0000021C 0000025C  48 00 00 20 */	b .L_0000023C			      |	/* 00000230 000003F8  91 61 00 08 */	stw r11, 0x8(r1)
.L_00000220:								      |	/* 00000234 000003FC  90 01 00 0C */	stw r0, 0xc(r1)
/* 00000220 00000260  39 3F 01 08 */	addi r9, r31, 0x108		      |	/* 00000238 00000400  91 41 00 10 */	stw r10, 0x10(r1)
/* 00000224 00000264  81 7F 01 08 */	lwz r11, 0x108(r31)		      |	/* 0000023C 00000404  C0 01 00 0C */	lfs f0, 0xc(r1)
/* 00000228 00000268  81 49 00 08 */	lwz r10, 0x8(r9)		      |	/* 00000240 00000408  7F E3 FB 78 */	mr r3, r31
/* 0000022C 0000026C  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 00000244 0000040C  3B C0 00 00 */	li r30, 0x0
/* 00000230 00000270  91 61 00 08 */	stw r11, 0x8(r1)		      |	/* 00000248 00000410  D0 1F 0D 54 */	stfs f0, 0xd54(r31)
/* 00000234 00000274  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 0000024C 00000414  48 00 00 01 */	bl fn_80182754
/* 00000238 00000278  91 41 00 10 */	stw r10, 0x10(r1)		      |	/* 00000250 00000418  80 03 05 C4 */	lwz r0, 0x5c4(r3)
.L_0000023C:								      |	/* 00000254 0000041C  60 00 00 40 */	ori r0, r0, 0x40
/* 0000023C 0000027C  C0 01 00 0C */	lfs f0, 0xc(r1)			      |	/* 00000258 00000420  90 03 05 C4 */	stw r0, 0x5c4(r3)
/* 00000240 00000280  7F E3 FB 78 */	mr r3, r31			      |	/* 0000025C 00000424  81 3F 02 28 */	lwz r9, 0x228(r31)
/* 00000244 00000284  3B C0 00 00 */	li r30, 0x0			      |	/* 00000260 00000428  2C 09 00 00 */	cmpwi r9, 0x0
/* 00000248 00000288  D0 1F 0D 54 */	stfs f0, 0xd54(r31)		      |	/* 00000264 0000042C  41 82 02 7C */	beq .text+0x27C
/* 0000024C 0000028C  48 00 00 01 */	bl fn_80182754			      |	/* 00000268 00000430  7F E3 FB 78 */	mr r3, r31
/* 00000250 00000290  80 03 05 C4 */	lwz r0, 0x5c4(r3)		      |	/* 0000026C 00000434  48 00 00 01 */	bl fn_800D2424
/* 00000254 00000294  60 00 00 40 */	ori r0, r0, 0x40		      |	/* 00000270 00000438  2C 03 00 00 */	cmpwi r3, 0x0
/* 00000258 00000298  90 03 05 C4 */	stw r0, 0x5c4(r3)		      |	/* 00000274 0000043C  41 82 02 7C */	beq .text+0x27C
/* 0000025C 0000029C  81 3F 02 28 */	lwz r9, 0x228(r31)		      |	/* 00000278 00000440  3B C0 00 01 */	li r30, 0x1
/* 00000260 000002A0  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 0000027C 00000444  2C 1E 00 00 */	cmpwi r30, 0x0
/* 00000264 000002A4  41 82 00 18 */	beq .L_0000027C			      |	/* 00000280 00000448  40 82 02 A0 */	bne .text+0x2A0
/* 00000268 000002A8  7F E3 FB 78 */	mr r3, r31			      |	/* 00000284 0000044C  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 0000026C 000002AC  48 00 00 01 */	bl fn_800D2424			      |	/* 00000288 00000450  38 80 00 01 */	li r4, 0x1
/* 00000270 000002B0  2C 03 00 00 */	cmpwi r3, 0x0			      |	.L_0000028C:
/* 00000274 000002B4  41 82 00 08 */	beq .L_0000027C			      |	/* 0000028C 00000454  A8 69 02 60 */	lha r3, 0x260(r9)
/* 00000278 000002B8  3B C0 00 01 */	li r30, 0x1			      |	/* 00000290 00000458  80 09 02 64 */	lwz r0, 0x264(r9)
.L_0000027C:								      |	/* 00000294 0000045C  7C 7F 1A 14 */	add r3, r31, r3
/* 0000027C 000002BC  2C 1E 00 00 */	cmpwi r30, 0x0			      |	/* 00000298 00000460  7C 08 03 A6 */	mtlr r0
/* 00000280 000002C0  40 82 00 20 */	bne .L_000002A0			      |	/* 0000029C 00000464  4E 80 00 21 */	blrl
/* 00000284 000002C4  81 3F 02 60 */	lwz r9, 0x260(r31)		      <
/* 00000288 000002C8  38 80 00 01 */	li r4, 0x1			      <
/* 0000028C 000002CC  A8 69 02 60 */	lha r3, 0x260(r9)		      <
/* 00000290 000002D0  80 09 02 64 */	lwz r0, 0x264(r9)		      <
/* 00000294 000002D4  7C 7F 1A 14 */	add r3, r31, r3			      <
/* 00000298 000002D8  7C 08 03 A6 */	mtlr r0				      <
/* 0000029C 000002DC  4E 80 00 21 */	blrl				      <
.L_000002A0:									.L_000002A0:
/* 000002A0 000002E0  80 01 00 34 */	lwz r0, 0x34(r1)		      |	/* 000002A0 00000468  80 01 00 34 */	lwz r0, 0x34(r1)
/* 000002A4 000002E4  7C 08 03 A6 */	mtlr r0				      |	/* 000002A4 0000046C  7C 08 03 A6 */	mtlr r0
/* 000002A8 000002E8  BB C1 00 20 */	lmw r30, 0x20(r1)		      |	.L_000002A8:
/* 000002AC 000002EC  CB E1 00 28 */	lfd f31, 0x28(r1)		      |	/* 000002A8 00000470  BB C1 00 20 */	lmw r30, 0x20(r1)
/* 000002B0 000002F0  38 21 00 30 */	addi r1, r1, 0x30		      |	/* 000002AC 00000474  CB E1 00 28 */	lfd f31, 0x28(r1)
/* 000002B4 000002F4  4E 80 00 20 */	blr				      |	/* 000002B0 00000478  38 21 00 30 */	addi r1, r1, 0x30
									      >	/* 000002B4 0000047C  4E 80 00 20 */	blr
.endfn fn_8016CD20								.endfn fn_8016CD20
									      >
									      >	# 0x00000000..0x0000000C | size: 0xC
									      >	.rodata
									      >	.balign 4
									      >		.4byte 0x00000000
									      >		.4byte 0x3C8EFA35
									      >		.4byte 0x3FBDE44E

```

## bosses_cmummyball production source

```cpp
extern "C" {
extern const float lbl_802815A0;
extern const float lbl_802815A4;
extern void* lbl_802A7BD0;

void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
void* Player__6CLevelCFi(void* level, int index);
void fn_801AEF60(void* self);

namespace Bosses {
struct CMummyBall {
    void AdvanceBounceMode();
};
}

static inline float GetModeTime(const char* self) {
    const char* mode = *(const char* const*)(self + 0x144);
    if (mode != 0)
        return *(const float*)(mode + 0x10);
    return lbl_802815A4;
}

void Bosses::CMummyBall::AdvanceBounceMode() {
    char* self = (char*)this;
    if (GetModeTime(self) > lbl_802815A0) {

    char* p20C = *(char**)(self + 0x20C);
    int isNull = (p20C == 0);
    char* m2 = p20C;
    char* sub1 = 0;
    if (!isNull)
        sub1 = *(char**)(m2 + 12);
    if (*(int*)(sub1 + 20) == 0)
        return;

    char* sub2 = 0;
    if (!isNull)
        sub2 = *(char**)(p20C + 12);
    void* hitActor = __opP6CActor__Ct8safe_ptr1Z6CActor(sub2 + 52);
    if (hitActor == Player__6CLevelCFi(*(void**)(self + 0x58), 0))
        return;

    {
        typedef void (*VFn4)(void*, int, void*, void*);
        char* vt = *(char**)(self + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 6, self, lbl_802A7BD0);
    }

    int count = *(int*)(self + 0x5A4) + 1;
    *(int*)(self + 0x5A4) = count;
    if (*(int*)(self + 0x59C) != 0) {
        *(int*)(self + 0x5A4) = 0;
        fn_801AEF60(self);
    } else if (count > 2) {
        *(int*)(self + 0x5A4) = 0;
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 5);
    } else {
        typedef void (*VFn)(void*, int);
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 0);
        vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 19);
    }
}
}
}

```

### Retail versus production assembly

```text
.include "macros.inc"								.include "macros.inc"
.file "bosses_cmummyball.cpp"							.file "bosses_cmummyball.cpp"

# 0x00000000..0x00000164 | size: 0x164					      |	# 0x00000000..0x00000160 | size: 0x160
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x164						      |	# .text:0x0 | size: 0x160
# Bosses::CMummyBall::AdvanceBounceMode						# Bosses::CMummyBall::AdvanceBounceMode
.fn AdvanceBounceMode__Q26Bosses10CMummyBall, global				.fn AdvanceBounceMode__Q26Bosses10CMummyBall, global
/* 00000000 00000040  94 21 FF F0 */	stwu r1, -0x10(r1)		      |	/* 00000000 0000019C  94 21 FF F0 */	stwu r1, -0x10(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 000001A0  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF C1 00 08 */	stmw r30, 0x8(r1)		      |	/* 00000008 000001A4  BF C1 00 08 */	stmw r30, 0x8(r1)
/* 0000000C 0000004C  90 01 00 14 */	stw r0, 0x14(r1)		      |	/* 0000000C 000001A8  90 01 00 14 */	stw r0, 0x14(r1)
/* 00000010 00000050  7C 7F 1B 78 */	mr r31, r3			      |	/* 00000010 000001AC  7C 7F 1B 78 */	mr r31, r3
/* 00000014 00000054  81 3F 01 44 */	lwz r9, 0x144(r31)		      |	/* 00000014 000001B0  81 3F 01 44 */	lwz r9, 0x144(r31)
/* 00000018 00000058  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 00000018 000001B4  2C 09 00 00 */	cmpwi r9, 0x0
/* 0000001C 0000005C  41 82 00 0C */	beq .L_00000028			      |	/* 0000001C 000001B8  41 82 00 28 */	beq .L_00000044
/* 00000020 00000060  C1 A9 00 10 */	lfs f13, 0x10(r9)		      |	/* 00000020 000001BC  C1 A9 00 10 */	lfs f13, 0x10(r9)
/* 00000024 00000064  48 00 00 0C */	b .L_00000030			      |	/* 00000024 000001C0  48 00 00 30 */	b .L_00000054
.L_00000028:								      |	/* 00000028 000001C4  3D 20 00 00 */	lis r9, lbl_802815A4@ha
/* 00000028 00000068  3D 20 00 00 */	lis r9, lbl_802815A4@ha		      |	/* 0000002C 000001C8  C1 A9 00 00 */	lfs f13, lbl_802815A4@l(r9)
/* 0000002C 0000006C  C1 A9 00 00 */	lfs f13, lbl_802815A4@l(r9)	      |	/* 00000030 000001CC  3D 20 00 00 */	lis r9, lbl_802815A0@ha
.L_00000030:								      |	/* 00000034 000001D0  C0 09 00 00 */	lfs f0, lbl_802815A0@l(r9)
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802815A0@ha		      |	/* 00000038 000001D4  FC 0D 00 00 */	fcmpu cr0, f13, f0
/* 00000034 00000074  C0 09 00 00 */	lfs f0, lbl_802815A0@l(r9)	      |	/* 0000003C 000001D8  40 81 01 4C */	ble .text+0x14C
/* 00000038 00000078  FC 0D 00 00 */	fcmpu cr0, f13, f0		      |	/* 00000040 000001DC  81 3F 02 0C */	lwz r9, 0x20c(r31)
/* 0000003C 0000007C  40 81 01 14 */	ble .L_00000150			      |	.L_00000044:
/* 00000040 00000080  81 3F 02 0C */	lwz r9, 0x20c(r31)		      |	/* 00000044 000001E0  39 60 00 00 */	li r11, 0x0
/* 00000044 00000084  39 40 00 00 */	li r10, 0x0			      |	/* 00000048 000001E4  21 49 00 00 */	subfic r10, r9, 0x0
/* 00000048 00000088  21 09 00 00 */	subfic r8, r9, 0x0		      |	/* 0000004C 000001E8  7C 0A 49 14 */	adde r0, r10, r9
/* 0000004C 0000008C  7C 08 49 14 */	adde r0, r8, r9			      |	/* 00000050 000001EC  2F 80 00 00 */	cmpwi cr7, r0, 0x0
/* 00000050 00000090  7D 2B 4B 78 */	mr r11, r9			      |	.L_00000054:
/* 00000054 00000094  2F 80 00 00 */	cmpwi cr7, r0, 0x0		      |	/* 00000054 000001F0  40 9E 00 5C */	bne cr7, .L_000000B0
/* 00000058 00000098  40 9E 00 08 */	bne cr7, .L_00000060		      |	/* 00000058 000001F4  81 69 00 0C */	lwz r11, 0xc(r9)
/* 0000005C 0000009C  81 4B 00 0C */	lwz r10, 0xc(r11)		      |	/* 0000005C 000001F8  80 0B 00 14 */	lwz r0, 0x14(r11)
.L_00000060:								      |	/* 00000060 000001FC  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000060 000000A0  80 0A 00 14 */	lwz r0, 0x14(r10)		      |	/* 00000064 00000200  41 82 01 4C */	beq .text+0x14C
/* 00000064 000000A4  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000068 00000204  38 60 00 00 */	li r3, 0x0
/* 00000068 000000A8  41 82 00 E8 */	beq .L_00000150			      |	/* 0000006C 00000208  40 9E 00 74 */	bne cr7, .L_000000E0
/* 0000006C 000000AC  38 60 00 00 */	li r3, 0x0			      |	/* 00000070 0000020C  80 69 00 0C */	lwz r3, 0xc(r9)
/* 00000070 000000B0  40 9E 00 08 */	bne cr7, .L_00000078		      |	/* 00000074 00000210  38 63 00 34 */	addi r3, r3, 0x34
/* 00000074 000000B4  80 69 00 0C */	lwz r3, 0xc(r9)			      |	/* 00000078 00000214  48 00 00 01 */	bl __opP6CActor__Ct8safe_ptr1Z6CActor
.L_00000078:								      |	/* 0000007C 00000218  7C 7E 1B 78 */	mr r30, r3
/* 00000078 000000B8  38 63 00 34 */	addi r3, r3, 0x34		      |	/* 00000080 0000021C  38 80 00 00 */	li r4, 0x0
/* 0000007C 000000BC  48 00 00 01 */	bl __opP6CActor__Ct8safe_ptr1Z6CActor |	/* 00000084 00000220  80 7F 00 58 */	lwz r3, 0x58(r31)
/* 00000080 000000C0  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000088 00000224  48 00 00 01 */	bl Player__6CLevelCFi
/* 00000084 000000C4  38 80 00 00 */	li r4, 0x0			      |	/* 0000008C 00000228  7C 1E 18 00 */	cmpw r30, r3
/* 00000088 000000C8  80 7F 00 58 */	lwz r3, 0x58(r31)		      |	/* 00000090 0000022C  41 82 01 4C */	beq .text+0x14C
/* 0000008C 000000CC  48 00 00 01 */	bl Player__6CLevelCFi		      |	/* 00000094 00000230  81 7F 02 60 */	lwz r11, 0x260(r31)
/* 00000090 000000D0  7C 1E 18 00 */	cmpw r30, r3			      |	/* 00000098 00000234  3D 20 00 00 */	lis r9, lbl_802A7BD0@ha
/* 00000094 000000D4  41 82 00 BC */	beq .L_00000150			      |	/* 0000009C 00000238  80 C9 00 00 */	lwz r6, lbl_802A7BD0@l(r9)
/* 00000098 000000D8  81 7F 02 60 */	lwz r11, 0x260(r31)		      |	/* 000000A0 0000023C  38 80 00 06 */	li r4, 0x6
/* 0000009C 000000DC  3D 20 00 00 */	lis r9, lbl_802A7BD0@ha		      |	/* 000000A4 00000240  80 0B 00 6C */	lwz r0, 0x6c(r11)
/* 000000A0 000000E0  80 C9 00 00 */	lwz r6, lbl_802A7BD0@l(r9)	      |	/* 000000A8 00000244  7F E5 FB 78 */	mr r5, r31
/* 000000A4 000000E4  38 80 00 06 */	li r4, 0x6			      |	/* 000000AC 00000248  A8 6B 00 68 */	lha r3, 0x68(r11)
/* 000000A8 000000E8  80 0B 00 6C */	lwz r0, 0x6c(r11)		      |	.L_000000B0:
/* 000000AC 000000EC  7F E5 FB 78 */	mr r5, r31			      |	/* 000000B0 0000024C  7C 08 03 A6 */	mtlr r0
/* 000000B0 000000F0  A8 6B 00 68 */	lha r3, 0x68(r11)		      |	/* 000000B4 00000250  7C 7F 1A 14 */	add r3, r31, r3
/* 000000B4 000000F4  7C 08 03 A6 */	mtlr r0				      |	/* 000000B8 00000254  4E 80 00 21 */	blrl
/* 000000B8 000000F8  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 000000BC 00000258  81 3F 05 A4 */	lwz r9, 0x5a4(r31)
/* 000000BC 000000FC  4E 80 00 21 */	blrl				      |	/* 000000C0 0000025C  80 1F 05 9C */	lwz r0, 0x59c(r31)
/* 000000C0 00000100  81 3F 05 A4 */	lwz r9, 0x5a4(r31)		      |	/* 000000C4 00000260  39 29 00 01 */	addi r9, r9, 0x1
/* 000000C4 00000104  80 1F 05 9C */	lwz r0, 0x59c(r31)		      |	/* 000000C8 00000264  2C 00 00 00 */	cmpwi r0, 0x0
/* 000000C8 00000108  39 29 00 01 */	addi r9, r9, 0x1		      |	/* 000000CC 00000268  91 3F 05 A4 */	stw r9, 0x5a4(r31)
/* 000000CC 0000010C  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 000000D0 0000026C  41 82 00 E8 */	beq .text+0xE8
/* 000000D0 00000110  91 3F 05 A4 */	stw r9, 0x5a4(r31)		      |	/* 000000D4 00000270  38 00 00 00 */	li r0, 0x0
/* 000000D4 00000114  41 82 00 18 */	beq .L_000000EC			      |	/* 000000D8 00000274  7F E3 FB 78 */	mr r3, r31
/* 000000D8 00000118  38 00 00 00 */	li r0, 0x0			      |	/* 000000DC 00000278  90 1F 05 A4 */	stw r0, 0x5a4(r31)
/* 000000DC 0000011C  7F E3 FB 78 */	mr r3, r31			      |	.L_000000E0:
/* 000000E0 00000120  90 1F 05 A4 */	stw r0, 0x5a4(r31)		      |	/* 000000E0 0000027C  48 00 00 01 */	bl fn_801AEF60
/* 000000E4 00000124  48 00 00 01 */	bl fn_801AEF60			      |	/* 000000E4 00000280  48 00 01 4C */	b .text+0x14C
/* 000000E8 00000128  48 00 00 68 */	b .L_00000150			      |	/* 000000E8 00000284  2C 09 00 02 */	cmpwi r9, 0x2
.L_000000EC:								      |	/* 000000EC 00000288  40 81 01 14 */	ble .text+0x114
/* 000000EC 0000012C  2C 09 00 02 */	cmpwi r9, 0x2			      |	/* 000000F0 0000028C  90 1F 05 A4 */	stw r0, 0x5a4(r31)
/* 000000F0 00000130  40 81 00 28 */	ble .L_00000118			      |	/* 000000F4 00000290  38 80 00 05 */	li r4, 0x5
/* 000000F4 00000134  90 1F 05 A4 */	stw r0, 0x5a4(r31)		      |	/* 000000F8 00000294  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 000000F8 00000138  38 80 00 05 */	li r4, 0x5			      |	/* 000000FC 00000298  A8 69 02 60 */	lha r3, 0x260(r9)
/* 000000FC 0000013C  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 00000100 0000029C  80 09 02 64 */	lwz r0, 0x264(r9)
/* 00000100 00000140  A8 69 02 60 */	lha r3, 0x260(r9)		      |	/* 00000104 000002A0  7C 7F 1A 14 */	add r3, r31, r3
/* 00000104 00000144  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 00000108 000002A4  7C 08 03 A6 */	mtlr r0
/* 00000108 00000148  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 0000010C 000002A8  4E 80 00 21 */	blrl
/* 0000010C 0000014C  7C 08 03 A6 */	mtlr r0				      |	/* 00000110 000002AC  48 00 01 4C */	b .text+0x14C
/* 00000110 00000150  4E 80 00 21 */	blrl				      |	/* 00000114 000002B0  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 00000114 00000154  48 00 00 3C */	b .L_00000150			      |	/* 00000118 000002B4  38 80 00 00 */	li r4, 0x0
.L_00000118:								      |	/* 0000011C 000002B8  80 09 02 64 */	lwz r0, 0x264(r9)
/* 00000118 00000158  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 00000120 000002BC  A8 69 02 60 */	lha r3, 0x260(r9)
/* 0000011C 0000015C  38 80 00 00 */	li r4, 0x0			      |	/* 00000124 000002C0  7C 08 03 A6 */	mtlr r0
/* 00000120 00000160  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 00000128 000002C4  7C 7F 1A 14 */	add r3, r31, r3
/* 00000124 00000164  A8 69 02 60 */	lha r3, 0x260(r9)		      |	/* 0000012C 000002C8  4E 80 00 21 */	blrl
/* 00000128 00000168  7C 08 03 A6 */	mtlr r0				      |	/* 00000130 000002CC  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 0000012C 0000016C  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 00000134 000002D0  38 80 00 13 */	li r4, 0x13
/* 00000130 00000170  4E 80 00 21 */	blrl				      |	/* 00000138 000002D4  A8 69 02 60 */	lha r3, 0x260(r9)
/* 00000134 00000174  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 0000013C 000002D8  80 09 02 64 */	lwz r0, 0x264(r9)
/* 00000138 00000178  38 80 00 13 */	li r4, 0x13			      |	/* 00000140 000002DC  7C 7F 1A 14 */	add r3, r31, r3
/* 0000013C 0000017C  A8 69 02 60 */	lha r3, 0x260(r9)		      |	/* 00000144 000002E0  7C 08 03 A6 */	mtlr r0
/* 00000140 00000180  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 00000148 000002E4  4E 80 00 21 */	blrl
/* 00000144 00000184  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 0000014C 000002E8  80 01 00 14 */	lwz r0, 0x14(r1)
/* 00000148 00000188  7C 08 03 A6 */	mtlr r0				      |	/* 00000150 000002EC  7C 08 03 A6 */	mtlr r0
/* 0000014C 0000018C  4E 80 00 21 */	blrl				      |	/* 00000154 000002F0  BB C1 00 08 */	lmw r30, 0x8(r1)
.L_00000150:								      |	/* 00000158 000002F4  38 21 00 10 */	addi r1, r1, 0x10
/* 00000150 00000190  80 01 00 14 */	lwz r0, 0x14(r1)		      |	/* 0000015C 000002F8  4E 80 00 20 */	blr
/* 00000154 00000194  7C 08 03 A6 */	mtlr r0				      <
/* 00000158 00000198  BB C1 00 08 */	lmw r30, 0x8(r1)		      <
/* 0000015C 0000019C  38 21 00 10 */	addi r1, r1, 0x10		      <
/* 00000160 000001A0  4E 80 00 20 */	blr				      <
.endfn AdvanceBounceMode__Q26Bosses10CMummyBall					.endfn AdvanceBounceMode__Q26Bosses10CMummyBall

```


## Subsequent shadow-energy tests

The 81/89 variant uses three named scaled-component values before storing the results. This preserves the arithmetic and call order. It fixes the first FPR mismatch but changes the scheduling of subsequent loads and stores. It remains NonMatching and was saved as partial game-source progress. fn_8017fe1c remains the sole completed promotion in this batch, committed as 701c426.

### shadow-shape-results.json

```text
0 FAIL fn_80188468 80/89 first@0064 reloc=None/None
1 FAIL fn_80188468 63/89 first@0018 reloc=None/None
2 FAIL fn_80188468 size 420/356
3 FAIL fn_80188468 81/89 first@0070 reloc=None/None
4 FAIL fn_80188468 80/89 first@0064 reloc=None/None
```

### shadow-life-results.json

```text
0 FAIL fn_80188468 80/89 first@0064 reloc=None/None
1 FAIL fn_80188468 80/89 first@0064 reloc=None/None
2 FAIL fn_80188468 80/89 first@0064 reloc=None/None
3 FAIL fn_80188468 80/89 first@0064 reloc=None/None
4 FAIL fn_80188468 80/89 first@0064 reloc=None/None
5 FAIL fn_80188468 80/89 first@0064 reloc=None/None
```

### shadow-direct-results.json

```text
0 FAIL fn_80188468 61/89 first@0018 reloc=None/None
1 FAIL fn_80188468 61/89 first@0018 reloc=None/None
2 FAIL fn_80188468 80/89 first@0064 reloc=None/None
3 FAIL fn_80188468 80/89 first@0064 reloc=None/None
```

### Retained partial source diff

```diff
--- 80/89 baseline
+++ 81/89 production
@@ -1,9 +1,12 @@
 struct Vec3 {
     float x, y, z;
     inline Vec3& operator*=(float s) {
-        x *= s;
-        y *= s;
-        z *= s;
+        float scaledX = x * s;
+        float scaledY = y * s;
+        float scaledZ = z * s;
+        x = scaledX;
+        y = scaledY;
+        z = scaledZ;
         return *this;
     }
 };
```
