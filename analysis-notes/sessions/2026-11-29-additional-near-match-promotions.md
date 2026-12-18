# Additional near-match promotions — 2026-11-29

Three additional units have completed all promotion gates: fn_8016cd20 (174/174), fn_80176ff4 (68/68), and fn_80176224 (92/92). Together with the initial fn_8017fe1c promotion, this investigation has promoted four units. The requested three additional promotions are complete.

## fn_8016cd20 — 174/174

Retail references lbl_8027A10C (zero), lbl_8027A110 (degrees-to-radians), and lbl_8027A114 (maximum pitch). Replacing local literals with these symbols resolved relocation differences. The zero symbol declaration must be mutable in this translation unit to retain the retail heading-store/load ordering. The linked DOL SHA-1 proves the resolved constant addresses and code match retail.

## fn_80176ff4 — 68/68

A shared WorkFrame holds the normal and difference vectors at retail stack offsets 0x08 and 0x18. Placement construction preserves helper return-by-value behavior while preventing slot reuse. The inline subtract method updates X, Z, then Y, restoring the retail FPR allocation and late Y store.

## Gates

Both units passed strict verify_unit --all, asmcheck with zero instructions, linked DOL SHA-1, report generation, and dashboard regeneration.

## fn_8016cd20 source diff

```diff
--- prior production
+++ Matching
@@ -11,6 +11,9 @@
 };
 
 extern "C" {
+extern float lbl_8027A10C;
+extern const float lbl_8027A110;
+extern const float lbl_8027A114;
     void fn_8016A064(void*, float);
     void fn_8017A820(void*, int);
     void BuildAngles__15CSchizoRotationFRC10quaternion(vector3*, const quaternion*);
@@ -44,24 +47,24 @@
 
     if (*(int*)((char*)self + 3456) == 0) {
         float rate1 = *(float*)((char*)self + 1244);
-        if (*(float*)((char*)self + 1444) == 0.0f) {
-            *(float*)((char*)self + 1436) = 0.0f;
+        if (*(float*)((char*)self + 1444) == lbl_8027A10C) {
+            *(float*)((char*)self + 1436) = lbl_8027A10C;
         } else {
-            *(float*)((char*)self + 1436) = rate1 * 0.017453292f * -*(float*)((char*)self + 1444) * dt;
+            *(float*)((char*)self + 1436) = rate1 * lbl_8027A110 * -*(float*)((char*)self + 1444) * dt;
         }
         *(float*)((char*)self + 3416) = x_ModAngle2__Ff(*(float*)((char*)self + 3416) + *(float*)((char*)self + 1436));
 
         float rate2 = *(float*)((char*)self + 1236);
-        if (*(float*)((char*)self + 1448) == 0.0f) {
-            *(float*)((char*)self + 1440) = 0.0f;
+        if (*(float*)((char*)self + 1448) == lbl_8027A10C) {
+            *(float*)((char*)self + 1440) = lbl_8027A10C;
         } else {
-            *(float*)((char*)self + 1440) = rate2 * 0.017453292f * *(float*)((char*)self + 1448) * dt;
+            *(float*)((char*)self + 1440) = rate2 * lbl_8027A110 * *(float*)((char*)self + 1448) * dt;
         }
         *(float*)((char*)self + 3420) += *(float*)((char*)self + 1440);
     }
 
-    float maxPitch = 1.4835298f;
-    float minPitch = *(float*)((char*)self + 1232) * 0.017453292f;
+    float maxPitch = lbl_8027A114;
+    float minPitch = *(float*)((char*)self + 1232) * lbl_8027A110;
     if (*(float*)((char*)self + 3420) > maxPitch) {
         *(float*)((char*)self + 3420) = maxPitch;
     } else if (*(float*)((char*)self + 3420) < minPitch) {
@@ -82,10 +85,10 @@
         }
 
         float angDiff = x_ModAngle2__Ff(*(float*)((char*)self + 3416) - angles.Y);
-        if (angDiff < 0.0f) {
+        if (angDiff < lbl_8027A10C) {
             angDiff = -angDiff;
         }
-        if (angDiff < 0.017453292f) {
+        if (angDiff < lbl_8027A110) {
             char* vtbl = *(char**)((char*)self + 608);
             char* desc = vtbl + 608;
             char* adj = (char*)self + *(short*)desc;
```

### Complete matching source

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
extern float lbl_8027A10C;
extern const float lbl_8027A110;
extern const float lbl_8027A114;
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
        if (*(float*)((char*)self + 1444) == lbl_8027A10C) {
            *(float*)((char*)self + 1436) = lbl_8027A10C;
        } else {
            *(float*)((char*)self + 1436) = rate1 * lbl_8027A110 * -*(float*)((char*)self + 1444) * dt;
        }
        *(float*)((char*)self + 3416) = x_ModAngle2__Ff(*(float*)((char*)self + 3416) + *(float*)((char*)self + 1436));

        float rate2 = *(float*)((char*)self + 1236);
        if (*(float*)((char*)self + 1448) == lbl_8027A10C) {
            *(float*)((char*)self + 1440) = lbl_8027A10C;
        } else {
            *(float*)((char*)self + 1440) = rate2 * lbl_8027A110 * *(float*)((char*)self + 1448) * dt;
        }
        *(float*)((char*)self + 3420) += *(float*)((char*)self + 1440);
    }

    float maxPitch = lbl_8027A114;
    float minPitch = *(float*)((char*)self + 1232) * lbl_8027A110;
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
        if (angDiff < lbl_8027A10C) {
            angDiff = -angDiff;
        }
        if (angDiff < lbl_8027A110) {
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

### Complete assembly comparison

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
/* 00000000 00000040  94 21 FF D0 */	stwu r1, -0x30(r1)		      |	/* 00000000 00000210  94 21 FF D0 */	stwu r1, -0x30(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000214  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  DB E1 00 28 */	stfd f31, 0x28(r1)		      |	/* 00000008 00000218  DB E1 00 28 */	stfd f31, 0x28(r1)
/* 0000000C 0000004C  BF C1 00 20 */	stmw r30, 0x20(r1)		      |	/* 0000000C 0000021C  BF C1 00 20 */	stmw r30, 0x20(r1)
/* 00000010 00000050  90 01 00 34 */	stw r0, 0x34(r1)		      |	/* 00000010 00000220  90 01 00 34 */	stw r0, 0x34(r1)
/* 00000014 00000054  7C 7F 1B 78 */	mr r31, r3			      |	/* 00000014 00000224  7C 7F 1B 78 */	mr r31, r3
/* 00000018 00000058  FF E0 08 90 */	fmr f31, f1			      |	/* 00000018 00000228  FF E0 08 90 */	fmr f31, f1
/* 0000001C 0000005C  48 00 00 01 */	bl fn_8016A064			      |	/* 0000001C 0000022C  48 00 00 01 */	bl fn_8016A064
/* 00000020 00000060  80 1F 08 4C */	lwz r0, 0x84c(r31)		      |	/* 00000020 00000230  80 1F 08 4C */	lwz r0, 0x84c(r31)
/* 00000024 00000064  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000024 00000234  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000028 00000068  40 82 00 14 */	bne .L_0000003C			      |	/* 00000028 00000238  40 82 00 3C */	bne .L_00000064
/* 0000002C 0000006C  7F E3 FB 78 */	mr r3, r31			      |	/* 0000002C 0000023C  7F E3 FB 78 */	mr r3, r31
/* 00000030 00000070  38 80 00 01 */	li r4, 0x1			      |	/* 00000030 00000240  38 80 00 01 */	li r4, 0x1
/* 00000034 00000074  48 00 00 01 */	bl fn_8017A820			      |	/* 00000034 00000244  48 00 00 01 */	bl fn_8017A820
/* 00000038 00000078  48 00 02 68 */	b .L_000002A0			      |	/* 00000038 00000248  48 00 02 A0 */	b .text+0x2A0
.L_0000003C:								      |	/* 0000003C 0000024C  80 1F 00 F4 */	lwz r0, 0xf4(r31)
/* 0000003C 0000007C  80 1F 00 F4 */	lwz r0, 0xf4(r31)		      |	/* 00000040 00000250  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000040 00000080  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000044 00000254  41 82 00 58 */	beq .L_0000009C
/* 00000044 00000084  41 82 00 14 */	beq .L_00000058			      |	/* 00000048 00000258  38 61 00 08 */	addi r3, r1, 0x8
/* 00000048 00000088  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 0000004C 0000025C  38 9F 00 F8 */	addi r4, r31, 0xf8
/* 0000004C 0000008C  38 9F 00 F8 */	addi r4, r31, 0xf8		      |	/* 00000050 00000260  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1
/* 00000050 00000090  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1 |	/* 00000054 00000264  48 00 00 74 */	b .L_000000C8
/* 00000054 00000094  48 00 00 20 */	b .L_00000074			      |	/* 00000058 00000268  39 3F 01 08 */	addi r9, r31, 0x108
.L_00000058:								      |	/* 0000005C 0000026C  81 7F 01 08 */	lwz r11, 0x108(r31)
/* 00000058 00000098  39 3F 01 08 */	addi r9, r31, 0x108		      |	/* 00000060 00000270  81 49 00 08 */	lwz r10, 0x8(r9)
/* 0000005C 0000009C  81 7F 01 08 */	lwz r11, 0x108(r31)		      |	.L_00000064:
/* 00000060 000000A0  81 49 00 08 */	lwz r10, 0x8(r9)		      |	/* 00000064 00000274  80 09 00 04 */	lwz r0, 0x4(r9)
/* 00000064 000000A4  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 00000068 00000278  91 61 00 08 */	stw r11, 0x8(r1)
/* 00000068 000000A8  91 61 00 08 */	stw r11, 0x8(r1)		      |	/* 0000006C 0000027C  90 01 00 0C */	stw r0, 0xc(r1)
/* 0000006C 000000AC  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 00000070 00000280  91 41 00 10 */	stw r10, 0x10(r1)
/* 00000070 000000B0  91 41 00 10 */	stw r10, 0x10(r1)		      |	/* 00000074 00000284  C1 81 00 0C */	lfs f12, 0xc(r1)
.L_00000074:								      |	/* 00000078 00000288  C1 BF 0D 54 */	lfs f13, 0xd54(r31)
/* 00000074 000000B4  C1 81 00 0C */	lfs f12, 0xc(r1)		      |	/* 0000007C 0000028C  C0 1F 0D 58 */	lfs f0, 0xd58(r31)
/* 00000078 000000B8  C1 BF 0D 54 */	lfs f13, 0xd54(r31)		      |	/* 00000080 00000290  ED AD 60 28 */	fsubs f13, f13, f12
/* 0000007C 000000BC  C0 1F 0D 58 */	lfs f0, 0xd58(r31)		      |	/* 00000084 00000294  80 1F 0D 80 */	lwz r0, 0xd80(r31)
/* 00000080 000000C0  ED AD 60 28 */	fsubs f13, f13, f12		      |	/* 00000088 00000298  EC 00 68 28 */	fsubs f0, f0, f13
/* 00000084 000000C4  80 1F 0D 80 */	lwz r0, 0xd80(r31)		      |	/* 0000008C 0000029C  D0 1F 0D 58 */	stfs f0, 0xd58(r31)
/* 00000088 000000C8  EC 00 68 28 */	fsubs f0, f0, f13		      |	/* 00000090 000002A0  2C 00 00 00 */	cmpwi r0, 0x0
/* 0000008C 000000CC  D0 1F 0D 58 */	stfs f0, 0xd58(r31)		      |	/* 00000094 000002A4  40 82 01 20 */	bne .L_000001B4
/* 00000090 000000D0  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000098 000002A8  3D 20 00 00 */	lis r9, lbl_8027A10C@ha
/* 00000094 000000D4  40 82 00 8C */	bne .L_00000120			      |	.L_0000009C:
/* 00000098 000000D8  3D 20 00 00 */	lis r9, lbl_8027A10C@ha		      |	/* 0000009C 000002AC  C1 BF 05 A4 */	lfs f13, 0x5a4(r31)
/* 0000009C 000000DC  C1 BF 05 A4 */	lfs f13, 0x5a4(r31)		      |	/* 000000A0 000002B0  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)
/* 000000A0 000000E0  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)	      |	/* 000000A4 000002B4  C1 9F 04 DC */	lfs f12, 0x4dc(r31)
/* 000000A4 000000E4  C1 9F 04 DC */	lfs f12, 0x4dc(r31)		      |	/* 000000A8 000002B8  FC 0D 00 00 */	fcmpu cr0, f13, f0
/* 000000A8 000000E8  FC 0D 00 00 */	fcmpu cr0, f13, f0		      |	/* 000000AC 000002BC  41 82 00 C8 */	beq .L_00000174
/* 000000AC 000000EC  41 82 00 1C */	beq .L_000000C8			      |	/* 000000B0 000002C0  3D 20 00 00 */	lis r9, lbl_8027A110@ha
/* 000000B0 000000F0  3D 20 00 00 */	lis r9, lbl_8027A110@ha		      |	/* 000000B4 000002C4  FD A0 68 50 */	fneg f13, f13
/* 000000B4 000000F4  FD A0 68 50 */	fneg f13, f13			      |	/* 000000B8 000002C8  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)
/* 000000B8 000000F8  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)	      |	/* 000000BC 000002CC  EC 0C 00 32 */	fmuls f0, f12, f0
/* 000000BC 000000FC  EC 0C 00 32 */	fmuls f0, f12, f0		      |	/* 000000C0 000002D0  EC 00 03 72 */	fmuls f0, f0, f13
/* 000000C0 00000100  EC 00 03 72 */	fmuls f0, f0, f13		      |	/* 000000C4 000002D4  EC 00 07 F2 */	fmuls f0, f0, f31
/* 000000C4 00000104  EC 00 07 F2 */	fmuls f0, f0, f31		      <
.L_000000C8:									.L_000000C8:
/* 000000C8 00000108  D0 1F 05 9C */	stfs f0, 0x59c(r31)		      |	/* 000000C8 000002D8  D0 1F 05 9C */	stfs f0, 0x59c(r31)
/* 000000CC 0000010C  C0 1F 0D 58 */	lfs f0, 0xd58(r31)		      |	/* 000000CC 000002DC  C0 1F 0D 58 */	lfs f0, 0xd58(r31)
/* 000000D0 00000110  C0 3F 05 9C */	lfs f1, 0x59c(r31)		      |	/* 000000D0 000002E0  C0 3F 05 9C */	lfs f1, 0x59c(r31)
/* 000000D4 00000114  EC 20 08 2A */	fadds f1, f0, f1		      |	/* 000000D4 000002E4  EC 20 08 2A */	fadds f1, f0, f1
/* 000000D8 00000118  48 00 00 01 */	bl x_ModAngle2__Ff		      |	/* 000000D8 000002E8  48 00 00 01 */	bl x_ModAngle2__Ff
/* 000000DC 0000011C  D0 3F 0D 58 */	stfs f1, 0xd58(r31)		      |	/* 000000DC 000002EC  D0 3F 0D 58 */	stfs f1, 0xd58(r31)
/* 000000E0 00000120  3D 20 00 00 */	lis r9, lbl_8027A10C@ha		      |	/* 000000E0 000002F0  3D 20 00 00 */	lis r9, lbl_8027A10C@ha
/* 000000E4 00000124  C1 BF 05 A8 */	lfs f13, 0x5a8(r31)		      |	/* 000000E4 000002F4  C1 BF 05 A8 */	lfs f13, 0x5a8(r31)
/* 000000E8 00000128  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)	      |	/* 000000E8 000002F8  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)
/* 000000EC 0000012C  C1 9F 04 D4 */	lfs f12, 0x4d4(r31)		      |	/* 000000EC 000002FC  C1 9F 04 D4 */	lfs f12, 0x4d4(r31)
/* 000000F0 00000130  FC 0D 00 00 */	fcmpu cr0, f13, f0		      |	/* 000000F0 00000300  FC 0D 00 00 */	fcmpu cr0, f13, f0
/* 000000F4 00000134  41 82 00 18 */	beq .L_0000010C			      |	/* 000000F4 00000304  41 82 01 0C */	beq .L_00000200
/* 000000F8 00000138  3D 20 00 00 */	lis r9, lbl_8027A110@ha		      |	/* 000000F8 00000308  3D 20 00 00 */	lis r9, lbl_8027A110@ha
/* 000000FC 0000013C  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)	      |	/* 000000FC 0000030C  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)
/* 00000100 00000140  EC 0C 00 32 */	fmuls f0, f12, f0		      |	/* 00000100 00000310  EC 0C 00 32 */	fmuls f0, f12, f0
/* 00000104 00000144  EC 00 03 72 */	fmuls f0, f0, f13		      |	/* 00000104 00000314  EC 00 03 72 */	fmuls f0, f0, f13
/* 00000108 00000148  EC 00 07 F2 */	fmuls f0, f0, f31		      |	/* 00000108 00000318  EC 00 07 F2 */	fmuls f0, f0, f31
.L_0000010C:								      |	/* 0000010C 0000031C  D0 1F 05 A0 */	stfs f0, 0x5a0(r31)
/* 0000010C 0000014C  D0 1F 05 A0 */	stfs f0, 0x5a0(r31)		      |	/* 00000110 00000320  C0 1F 0D 5C */	lfs f0, 0xd5c(r31)
/* 00000110 00000150  C0 1F 0D 5C */	lfs f0, 0xd5c(r31)		      |	/* 00000114 00000324  C1 BF 05 A0 */	lfs f13, 0x5a0(r31)
/* 00000114 00000154  C1 BF 05 A0 */	lfs f13, 0x5a0(r31)		      |	/* 00000118 00000328  EC 00 68 2A */	fadds f0, f0, f13
/* 00000118 00000158  EC 00 68 2A */	fadds f0, f0, f13		      |	/* 0000011C 0000032C  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)
/* 0000011C 0000015C  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)		      |	/* 00000120 00000330  3D 20 00 00 */	lis r9, lbl_8027A114@ha
.L_00000120:								      |	/* 00000124 00000334  3D 60 00 00 */	lis r11, lbl_8027A110@ha
/* 00000120 00000160  3D 20 00 00 */	lis r9, lbl_8027A114@ha		      |	/* 00000128 00000338  C1 69 00 00 */	lfs f11, lbl_8027A114@l(r9)
/* 00000124 00000164  3D 60 00 00 */	lis r11, lbl_8027A110@ha	      |	/* 0000012C 0000033C  C1 AB 00 00 */	lfs f13, lbl_8027A110@l(r11)
/* 00000128 00000168  C1 69 00 00 */	lfs f11, lbl_8027A114@l(r9)	      |	/* 00000130 00000340  C0 1F 04 D0 */	lfs f0, 0x4d0(r31)
/* 0000012C 0000016C  C1 AB 00 00 */	lfs f13, lbl_8027A110@l(r11)	      |	/* 00000134 00000344  C1 9F 0D 5C */	lfs f12, 0xd5c(r31)
/* 00000130 00000170  C0 1F 04 D0 */	lfs f0, 0x4d0(r31)		      |	/* 00000138 00000348  EC 00 03 72 */	fmuls f0, f0, f13
/* 00000134 00000174  C1 9F 0D 5C */	lfs f12, 0xd5c(r31)		      |	/* 0000013C 0000034C  FC 0C 58 00 */	fcmpu cr0, f12, f11
/* 00000138 00000178  EC 00 03 72 */	fmuls f0, f0, f13		      |	/* 00000140 00000350  40 81 01 4C */	ble .L_0000028C
/* 0000013C 0000017C  FC 0C 58 00 */	fcmpu cr0, f12, f11		      |	/* 00000144 00000354  D1 7F 0D 5C */	stfs f11, 0xd5c(r31)
/* 00000140 00000180  40 81 00 0C */	ble .L_0000014C			      |	/* 00000148 00000358  48 00 01 58 */	b .L_000002A0
/* 00000144 00000184  D1 7F 0D 5C */	stfs f11, 0xd5c(r31)		      |	/* 0000014C 0000035C  FC 0C 00 00 */	fcmpu cr0, f12, f0
/* 00000148 00000188  48 00 00 10 */	b .L_00000158			      |	/* 00000150 00000360  40 80 01 58 */	bge .L_000002A8
.L_0000014C:								      |	/* 00000154 00000364  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)
/* 0000014C 0000018C  FC 0C 00 00 */	fcmpu cr0, f12, f0		      |	/* 00000158 00000368  FC 20 F8 90 */	fmr f1, f31
/* 00000150 00000190  40 80 00 08 */	bge .L_00000158			      |	/* 0000015C 0000036C  7F E3 FB 78 */	mr r3, r31
/* 00000154 00000194  D0 1F 0D 5C */	stfs f0, 0xd5c(r31)		      |	/* 00000160 00000370  48 00 00 01 */	bl fn_8016CABC
.L_00000158:								      |	/* 00000164 00000374  7F E3 FB 78 */	mr r3, r31
/* 00000158 00000198  FC 20 F8 90 */	fmr f1, f31			      |	/* 00000168 00000378  48 00 00 01 */	bl fn_801777D0
/* 0000015C 0000019C  7F E3 FB 78 */	mr r3, r31			      |	/* 0000016C 0000037C  80 1F 0D 80 */	lwz r0, 0xd80(r31)
/* 00000160 000001A0  48 00 00 01 */	bl fn_8016CABC			      |	/* 00000170 00000380  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000164 000001A4  7F E3 FB 78 */	mr r3, r31			      |	.L_00000174:
/* 00000168 000001A8  48 00 00 01 */	bl fn_801777D0			      |	/* 00000174 00000384  41 82 02 04 */	beq .text+0x204
/* 0000016C 000001AC  80 1F 0D 80 */	lwz r0, 0xd80(r31)		      |	/* 00000178 00000388  80 1F 00 F4 */	lwz r0, 0xf4(r31)
/* 00000170 000001B0  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 0000017C 0000038C  2C 00 00 00 */	cmpwi r0, 0x0
/* 00000174 000001B4  41 82 00 90 */	beq .L_00000204			      |	/* 00000180 00000390  41 82 01 94 */	beq .text+0x194
/* 00000178 000001B8  80 1F 00 F4 */	lwz r0, 0xf4(r31)		      |	/* 00000184 00000394  38 61 00 08 */	addi r3, r1, 0x8
/* 0000017C 000001BC  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 00000188 00000398  38 9F 00 F8 */	addi r4, r31, 0xf8
/* 00000180 000001C0  41 82 00 14 */	beq .L_00000194			      |	/* 0000018C 0000039C  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1
/* 00000184 000001C4  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 00000190 000003A0  48 00 01 B0 */	b .text+0x1B0
/* 00000188 000001C8  38 9F 00 F8 */	addi r4, r31, 0xf8		      |	/* 00000194 000003A4  39 3F 01 08 */	addi r9, r31, 0x108
/* 0000018C 000001CC  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1 |	/* 00000198 000003A8  81 7F 01 08 */	lwz r11, 0x108(r31)
/* 00000190 000001D0  48 00 00 20 */	b .L_000001B0			      |	/* 0000019C 000003AC  81 49 00 08 */	lwz r10, 0x8(r9)
.L_00000194:								      |	/* 000001A0 000003B0  80 09 00 04 */	lwz r0, 0x4(r9)
/* 00000194 000001D4  39 3F 01 08 */	addi r9, r31, 0x108		      |	/* 000001A4 000003B4  91 61 00 08 */	stw r11, 0x8(r1)
/* 00000198 000001D8  81 7F 01 08 */	lwz r11, 0x108(r31)		      |	/* 000001A8 000003B8  90 01 00 0C */	stw r0, 0xc(r1)
/* 0000019C 000001DC  81 49 00 08 */	lwz r10, 0x8(r9)		      |	/* 000001AC 000003BC  91 41 00 10 */	stw r10, 0x10(r1)
/* 000001A0 000001E0  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 000001B0 000003C0  C0 1F 0D 58 */	lfs f0, 0xd58(r31)
/* 000001A4 000001E4  91 61 00 08 */	stw r11, 0x8(r1)		      |	.L_000001B4:
/* 000001A8 000001E8  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 000001B4 000003C4  C0 21 00 0C */	lfs f1, 0xc(r1)
/* 000001AC 000001EC  91 41 00 10 */	stw r10, 0x10(r1)		      |	/* 000001B8 000003C8  EC 20 08 28 */	fsubs f1, f0, f1
.L_000001B0:								      |	/* 000001BC 000003CC  48 00 00 01 */	bl x_ModAngle2__Ff
/* 000001B0 000001F0  C0 1F 0D 58 */	lfs f0, 0xd58(r31)		      |	/* 000001C0 000003D0  3D 20 00 00 */	lis r9, lbl_8027A10C@ha
/* 000001B4 000001F4  C0 21 00 0C */	lfs f1, 0xc(r1)			      |	/* 000001C4 000003D4  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)
/* 000001B8 000001F8  EC 20 08 28 */	fsubs f1, f0, f1		      |	/* 000001C8 000003D8  FC 01 00 00 */	fcmpu cr0, f1, f0
/* 000001BC 000001FC  48 00 00 01 */	bl x_ModAngle2__Ff		      |	/* 000001CC 000003DC  40 80 01 D4 */	bge .text+0x1D4
/* 000001C0 00000200  3D 20 00 00 */	lis r9, lbl_8027A10C@ha		      |	/* 000001D0 000003E0  FC 20 08 50 */	fneg f1, f1
/* 000001C4 00000204  C0 09 00 00 */	lfs f0, lbl_8027A10C@l(r9)	      |	/* 000001D4 000003E4  3D 20 00 00 */	lis r9, lbl_8027A110@ha
/* 000001C8 00000208  FC 01 00 00 */	fcmpu cr0, f1, f0		      |	/* 000001D8 000003E8  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)
/* 000001CC 0000020C  40 80 00 08 */	bge .L_000001D4			      |	/* 000001DC 000003EC  FC 01 00 00 */	fcmpu cr0, f1, f0
/* 000001D0 00000210  FC 20 08 50 */	fneg f1, f1			      |	/* 000001E0 000003F0  40 80 02 04 */	bge .text+0x204
.L_000001D4:								      |	/* 000001E4 000003F4  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 000001D4 00000214  3D 20 00 00 */	lis r9, lbl_8027A110@ha		      |	/* 000001E8 000003F8  38 80 00 01 */	li r4, 0x1
/* 000001D8 00000218  C0 09 00 00 */	lfs f0, lbl_8027A110@l(r9)	      |	/* 000001EC 000003FC  A8 69 02 60 */	lha r3, 0x260(r9)
/* 000001DC 0000021C  FC 01 00 00 */	fcmpu cr0, f1, f0		      |	/* 000001F0 00000400  80 09 02 64 */	lwz r0, 0x264(r9)
/* 000001E0 00000220  40 80 00 24 */	bge .L_00000204			      |	/* 000001F4 00000404  7C 7F 1A 14 */	add r3, r31, r3
/* 000001E4 00000224  81 3F 02 60 */	lwz r9, 0x260(r31)		      |	/* 000001F8 00000408  7C 08 03 A6 */	mtlr r0
/* 000001E8 00000228  38 80 00 01 */	li r4, 0x1			      |	/* 000001FC 0000040C  4E 80 00 21 */	blrl
/* 000001EC 0000022C  A8 69 02 60 */	lha r3, 0x260(r9)		      |	.L_00000200:
/* 000001F0 00000230  80 09 02 64 */	lwz r0, 0x264(r9)		      |	/* 00000200 00000410  48 00 02 A0 */	b .text+0x2A0
/* 000001F4 00000234  7C 7F 1A 14 */	add r3, r31, r3			      |	/* 00000204 00000414  80 1F 00 F4 */	lwz r0, 0xf4(r31)
/* 000001F8 00000238  7C 08 03 A6 */	mtlr r0				      |	/* 00000208 00000418  2C 00 00 00 */	cmpwi r0, 0x0
/* 000001FC 0000023C  4E 80 00 21 */	blrl				      |	/* 0000020C 0000041C  41 82 02 20 */	beq .text+0x220
/* 00000200 00000240  48 00 00 A0 */	b .L_000002A0			      |	/* 00000210 00000420  38 61 00 08 */	addi r3, r1, 0x8
.L_00000204:								      |	/* 00000214 00000424  38 9F 00 F8 */	addi r4, r31, 0xf8
/* 00000204 00000244  80 1F 00 F4 */	lwz r0, 0xf4(r31)		      |	/* 00000218 00000428  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1
/* 00000208 00000248  2C 00 00 00 */	cmpwi r0, 0x0			      |	/* 0000021C 0000042C  48 00 02 3C */	b .text+0x23C
/* 0000020C 0000024C  41 82 00 14 */	beq .L_00000220			      |	/* 00000220 00000430  39 3F 01 08 */	addi r9, r31, 0x108
/* 00000210 00000250  38 61 00 08 */	addi r3, r1, 0x8		      |	/* 00000224 00000434  81 7F 01 08 */	lwz r11, 0x108(r31)
/* 00000214 00000254  38 9F 00 F8 */	addi r4, r31, 0xf8		      |	/* 00000228 00000438  81 49 00 08 */	lwz r10, 0x8(r9)
/* 00000218 00000258  48 00 00 01 */	bl BuildAngles__15CSchizoRotationFRC1 |	/* 0000022C 0000043C  80 09 00 04 */	lwz r0, 0x4(r9)
/* 0000021C 0000025C  48 00 00 20 */	b .L_0000023C			      |	/* 00000230 00000440  91 61 00 08 */	stw r11, 0x8(r1)
.L_00000220:								      |	/* 00000234 00000444  90 01 00 0C */	stw r0, 0xc(r1)
/* 00000220 00000260  39 3F 01 08 */	addi r9, r31, 0x108		      |	/* 00000238 00000448  91 41 00 10 */	stw r10, 0x10(r1)
/* 00000224 00000264  81 7F 01 08 */	lwz r11, 0x108(r31)		      |	/* 0000023C 0000044C  C0 01 00 0C */	lfs f0, 0xc(r1)
/* 00000228 00000268  81 49 00 08 */	lwz r10, 0x8(r9)		      |	/* 00000240 00000450  7F E3 FB 78 */	mr r3, r31
/* 0000022C 0000026C  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 00000244 00000454  3B C0 00 00 */	li r30, 0x0
/* 00000230 00000270  91 61 00 08 */	stw r11, 0x8(r1)		      |	/* 00000248 00000458  D0 1F 0D 54 */	stfs f0, 0xd54(r31)
/* 00000234 00000274  90 01 00 0C */	stw r0, 0xc(r1)			      |	/* 0000024C 0000045C  48 00 00 01 */	bl fn_80182754
/* 00000238 00000278  91 41 00 10 */	stw r10, 0x10(r1)		      |	/* 00000250 00000460  80 03 05 C4 */	lwz r0, 0x5c4(r3)
.L_0000023C:								      |	/* 00000254 00000464  60 00 00 40 */	ori r0, r0, 0x40
/* 0000023C 0000027C  C0 01 00 0C */	lfs f0, 0xc(r1)			      |	/* 00000258 00000468  90 03 05 C4 */	stw r0, 0x5c4(r3)
/* 00000240 00000280  7F E3 FB 78 */	mr r3, r31			      |	/* 0000025C 0000046C  81 3F 02 28 */	lwz r9, 0x228(r31)
/* 00000244 00000284  3B C0 00 00 */	li r30, 0x0			      |	/* 00000260 00000470  2C 09 00 00 */	cmpwi r9, 0x0
/* 00000248 00000288  D0 1F 0D 54 */	stfs f0, 0xd54(r31)		      |	/* 00000264 00000474  41 82 02 7C */	beq .text+0x27C
/* 0000024C 0000028C  48 00 00 01 */	bl fn_80182754			      |	/* 00000268 00000478  7F E3 FB 78 */	mr r3, r31
/* 00000250 00000290  80 03 05 C4 */	lwz r0, 0x5c4(r3)		      |	/* 0000026C 0000047C  48 00 00 01 */	bl fn_800D2424
/* 00000254 00000294  60 00 00 40 */	ori r0, r0, 0x40		      |	/* 00000270 00000480  2C 03 00 00 */	cmpwi r3, 0x0
/* 00000258 00000298  90 03 05 C4 */	stw r0, 0x5c4(r3)		      |	/* 00000274 00000484  41 82 02 7C */	beq .text+0x27C
/* 0000025C 0000029C  81 3F 02 28 */	lwz r9, 0x228(r31)		      |	/* 00000278 00000488  3B C0 00 01 */	li r30, 0x1
/* 00000260 000002A0  2C 09 00 00 */	cmpwi r9, 0x0			      |	/* 0000027C 0000048C  2C 1E 00 00 */	cmpwi r30, 0x0
/* 00000264 000002A4  41 82 00 18 */	beq .L_0000027C			      |	/* 00000280 00000490  40 82 02 A0 */	bne .text+0x2A0
/* 00000268 000002A8  7F E3 FB 78 */	mr r3, r31			      |	/* 00000284 00000494  81 3F 02 60 */	lwz r9, 0x260(r31)
/* 0000026C 000002AC  48 00 00 01 */	bl fn_800D2424			      |	/* 00000288 00000498  38 80 00 01 */	li r4, 0x1
/* 00000270 000002B0  2C 03 00 00 */	cmpwi r3, 0x0			      |	.L_0000028C:
/* 00000274 000002B4  41 82 00 08 */	beq .L_0000027C			      |	/* 0000028C 0000049C  A8 69 02 60 */	lha r3, 0x260(r9)
/* 00000278 000002B8  3B C0 00 01 */	li r30, 0x1			      |	/* 00000290 000004A0  80 09 02 64 */	lwz r0, 0x264(r9)
.L_0000027C:								      |	/* 00000294 000004A4  7C 7F 1A 14 */	add r3, r31, r3
/* 0000027C 000002BC  2C 1E 00 00 */	cmpwi r30, 0x0			      |	/* 00000298 000004A8  7C 08 03 A6 */	mtlr r0
/* 00000280 000002C0  40 82 00 20 */	bne .L_000002A0			      |	/* 0000029C 000004AC  4E 80 00 21 */	blrl
/* 00000284 000002C4  81 3F 02 60 */	lwz r9, 0x260(r31)		      <
/* 00000288 000002C8  38 80 00 01 */	li r4, 0x1			      <
/* 0000028C 000002CC  A8 69 02 60 */	lha r3, 0x260(r9)		      <
/* 00000290 000002D0  80 09 02 64 */	lwz r0, 0x264(r9)		      <
/* 00000294 000002D4  7C 7F 1A 14 */	add r3, r31, r3			      <
/* 00000298 000002D8  7C 08 03 A6 */	mtlr r0				      <
/* 0000029C 000002DC  4E 80 00 21 */	blrl				      <
.L_000002A0:									.L_000002A0:
/* 000002A0 000002E0  80 01 00 34 */	lwz r0, 0x34(r1)		      |	/* 000002A0 000004B0  80 01 00 34 */	lwz r0, 0x34(r1)
/* 000002A4 000002E4  7C 08 03 A6 */	mtlr r0				      |	/* 000002A4 000004B4  7C 08 03 A6 */	mtlr r0
/* 000002A8 000002E8  BB C1 00 20 */	lmw r30, 0x20(r1)		      |	.L_000002A8:
/* 000002AC 000002EC  CB E1 00 28 */	lfd f31, 0x28(r1)		      |	/* 000002A8 000004B8  BB C1 00 20 */	lmw r30, 0x20(r1)
/* 000002B0 000002F0  38 21 00 30 */	addi r1, r1, 0x30		      |	/* 000002AC 000004BC  CB E1 00 28 */	lfd f31, 0x28(r1)
/* 000002B4 000002F4  4E 80 00 20 */	blr				      |	/* 000002B0 000004C0  38 21 00 30 */	addi r1, r1, 0x30
									      >	/* 000002B4 000004C4  4E 80 00 20 */	blr
.endfn fn_8016CD20								.endfn fn_8016CD20

```

## fn_80176ff4 source diff

```diff
--- prior production
+++ Matching
@@ -1,8 +1,11 @@
+inline void* operator new(unsigned int,void* p) {return p;}
 
 struct Vec3 {
     float x, y, z;
+ inline void subtract(const Vec3* other,float zero) {x-=other->x; z-=other->z; y=zero; }
 };
 
+struct WorkFrame { Vec3 normal; int pad0; Vec3 diff; int pad1; };
 extern "C" {
 extern const float lbl_8027A510;
 extern const float lbl_8027A514;
@@ -14,12 +17,13 @@
 }
 
 int fn_80176FF4(const char* self, const char* col) {
+    WorkFrame frame;
     int ret = 0;
     int ok = 0;
     unsigned int type = *(const unsigned int*)(col + 0x60);
     if (type >= 1 && type <= 2) {
-        Vec3 normal = FaceNormal__10CCollisionCFv(col);
-        if (normal.y > lbl_8027A510) {
+        new (&frame.normal) Vec3(FaceNormal__10CCollisionCFv(col));
+        if (frame.normal.y > lbl_8027A510) {
             const char* obj = *(const char* const*)(col + 0x34);
             if (HasFlag(obj, 2) || HasFlag(obj, 0x100)) {
                 ok = 1;
@@ -28,12 +32,10 @@
     }
 
     if (ok != 0) {
-        Vec3 diff = *(const Vec3*)(col + 0x18);
+        new (&frame.diff) Vec3(*(const Vec3*)(col + 0x18));
         float zero = lbl_8027A510;
-        diff.x -= *(const float*)(self + 0x48);
-        diff.y = zero;
-        diff.z -= *(const float*)(self + 0x50);
-        if (diff.x * diff.x + zero + diff.z * diff.z < lbl_8027A514) {
+        frame.diff.subtract((const Vec3*)(self + 0x48),zero);
+        if (frame.diff.x * frame.diff.x + zero + frame.diff.z * frame.diff.z < lbl_8027A514) {
             ret = 1;
         }
     }
```

### Complete matching source

```cpp
inline void* operator new(unsigned int,void* p) {return p;}

struct Vec3 {
    float x, y, z;
 inline void subtract(const Vec3* other,float zero) {x-=other->x; z-=other->z; y=zero; }
};

struct WorkFrame { Vec3 normal; int pad0; Vec3 diff; int pad1; };
extern "C" {
extern const float lbl_8027A510;
extern const float lbl_8027A514;

Vec3 FaceNormal__10CCollisionCFv(const void* col);

static inline bool HasFlag(const char* p, unsigned int mask) {
    return (*(const unsigned int*)(p + 0x34) & mask) != 0;
}

int fn_80176FF4(const char* self, const char* col) {
    WorkFrame frame;
    int ret = 0;
    int ok = 0;
    unsigned int type = *(const unsigned int*)(col + 0x60);
    if (type >= 1 && type <= 2) {
        new (&frame.normal) Vec3(FaceNormal__10CCollisionCFv(col));
        if (frame.normal.y > lbl_8027A510) {
            const char* obj = *(const char* const*)(col + 0x34);
            if (HasFlag(obj, 2) || HasFlag(obj, 0x100)) {
                ok = 1;
            }
        }
    }

    if (ok != 0) {
        new (&frame.diff) Vec3(*(const Vec3*)(col + 0x18));
        float zero = lbl_8027A510;
        frame.diff.subtract((const Vec3*)(self + 0x48),zero);
        if (frame.diff.x * frame.diff.x + zero + frame.diff.z * frame.diff.z < lbl_8027A514) {
            ret = 1;
        }
    }
    return ret;
}
}

```

### Complete assembly comparison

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
/* 00000000 00000040  94 21 FF C8 */	stwu r1, -0x38(r1)		      |	/* 00000000 00000118  94 21 FF C8 */	stwu r1, -0x38(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 0000011C  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 28 */	stmw r28, 0x28(r1)		      |	/* 00000008 00000120  BF 81 00 28 */	stmw r28, 0x28(r1)
/* 0000000C 0000004C  90 01 00 3C */	stw r0, 0x3c(r1)		      |	/* 0000000C 00000124  90 01 00 3C */	stw r0, 0x3c(r1)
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
/* 0000008C 000000CC  41 82 00 6C */	beq .L_000000F8			      |	/* 0000009C 000001B4  39 61 00 18 */	addi r11, r1, 0x18
/* 00000090 000000D0  81 5F 00 18 */	lwz r10, 0x18(r31)		      |	/* 000000A0 000001B8  80 09 00 04 */	lwz r0, 0x4(r9)
/* 00000094 000000D4  39 3F 00 18 */	addi r9, r31, 0x18		      |	/* 000000A4 000001BC  3C E0 00 00 */	lis r7, lbl_8027A510@ha
/* 00000098 000000D8  81 09 00 08 */	lwz r8, 0x8(r9)			      |	/* 000000A8 000001C0  91 41 00 18 */	stw r10, 0x18(r1)
/* 0000009C 000000DC  39 61 00 18 */	addi r11, r1, 0x18		      |	/* 000000AC 000001C4  3D 20 00 00 */	lis r9, lbl_8027A514@ha
/* 000000A0 000000E0  80 09 00 04 */	lwz r0, 0x4(r9)			      |	/* 000000B0 000001C8  91 0B 00 08 */	stw r8, 0x8(r11)
/* 000000A4 000000E4  3C E0 00 00 */	lis r7, lbl_8027A510@ha		      |	.L_000000B4:
/* 000000A8 000000E8  91 41 00 18 */	stw r10, 0x18(r1)		      |	/* 000000B4 000001CC  90 0B 00 04 */	stw r0, 0x4(r11)
/* 000000AC 000000EC  3D 20 00 00 */	lis r9, lbl_8027A514@ha		      |	/* 000000B8 000001D0  C1 27 00 00 */	lfs f9, lbl_8027A510@l(r7)
/* 000000B0 000000F0  91 0B 00 08 */	stw r8, 0x8(r11)		      |	/* 000000BC 000001D4  C1 9E 00 48 */	lfs f12, 0x48(r30)
/* 000000B4 000000F4  90 0B 00 04 */	stw r0, 0x4(r11)		      |	.L_000000C0:
/* 000000B8 000000F8  C1 27 00 00 */	lfs f9, lbl_8027A510@l(r7)	      |	/* 000000C0 000001D8  C1 A1 00 18 */	lfs f13, 0x18(r1)
/* 000000BC 000000FC  C1 9E 00 48 */	lfs f12, 0x48(r30)		      |	/* 000000C4 000001DC  C1 7E 00 50 */	lfs f11, 0x50(r30)
/* 000000C0 00000100  C1 A1 00 18 */	lfs f13, 0x18(r1)		      |	/* 000000C8 000001E0  C0 01 00 20 */	lfs f0, 0x20(r1)
/* 000000C4 00000104  C1 7E 00 50 */	lfs f11, 0x50(r30)		      |	/* 000000CC 000001E4  ED AD 60 28 */	fsubs f13, f13, f12
/* 000000C8 00000108  C0 01 00 20 */	lfs f0, 0x20(r1)		      |	.L_000000D0:
/* 000000CC 0000010C  ED AD 60 28 */	fsubs f13, f13, f12		      |	/* 000000D0 000001E8  ED 8D 4B 7A */	fmadds f12, f13, f13, f9
/* 000000D0 00000110  ED 8D 4B 7A */	fmadds f12, f13, f13, f9	      |	/* 000000D4 000001EC  C1 49 00 00 */	lfs f10, lbl_8027A514@l(r9)
/* 000000D4 00000114  C1 49 00 00 */	lfs f10, lbl_8027A514@l(r9)	      |	/* 000000D8 000001F0  EC 00 58 28 */	fsubs f0, f0, f11
/* 000000D8 00000118  EC 00 58 28 */	fsubs f0, f0, f11		      |	/* 000000DC 000001F4  D1 A1 00 18 */	stfs f13, 0x18(r1)
/* 000000DC 0000011C  D1 A1 00 18 */	stfs f13, 0x18(r1)		      |	/* 000000E0 000001F8  ED 80 60 3A */	fmadds f12, f0, f0, f12
/* 000000E0 00000120  ED 80 60 3A */	fmadds f12, f0, f0, f12		      |	/* 000000E4 000001FC  D0 01 00 20 */	stfs f0, 0x20(r1)
/* 000000E4 00000124  D0 01 00 20 */	stfs f0, 0x20(r1)		      |	/* 000000E8 00000200  FC 0C 50 00 */	fcmpu cr0, f12, f10
/* 000000E8 00000128  FC 0C 50 00 */	fcmpu cr0, f12, f10		      |	.L_000000EC:
/* 000000EC 0000012C  D1 21 00 1C */	stfs f9, 0x1c(r1)		      |	/* 000000EC 00000204  D1 21 00 1C */	stfs f9, 0x1c(r1)
/* 000000F0 00000130  40 80 00 08 */	bge .L_000000F8			      |	.L_000000F0:
/* 000000F4 00000134  3B 80 00 01 */	li r28, 0x1			      |	/* 000000F0 00000208  40 80 00 F8 */	bge .text+0xF8
.L_000000F8:								      |	/* 000000F4 0000020C  3B 80 00 01 */	li r28, 0x1
/* 000000F8 00000138  7F 83 E3 78 */	mr r3, r28			      |	/* 000000F8 00000210  7F 83 E3 78 */	mr r3, r28
/* 000000FC 0000013C  80 01 00 3C */	lwz r0, 0x3c(r1)		      |	/* 000000FC 00000214  80 01 00 3C */	lwz r0, 0x3c(r1)
/* 00000100 00000140  7C 08 03 A6 */	mtlr r0				      |	/* 00000100 00000218  7C 08 03 A6 */	mtlr r0
/* 00000104 00000144  BB 81 00 28 */	lmw r28, 0x28(r1)		      |	/* 00000104 0000021C  BB 81 00 28 */	lmw r28, 0x28(r1)
/* 00000108 00000148  38 21 00 38 */	addi r1, r1, 0x38		      |	.L_00000108:
/* 0000010C 0000014C  4E 80 00 20 */	blr				      |	/* 00000108 00000220  38 21 00 38 */	addi r1, r1, 0x38
									      >	/* 0000010C 00000224  4E 80 00 20 */	blr
.endfn fn_80176FF4								.endfn fn_80176FF4

```

## cd20-qual-results.json

```text
0 FAIL fn_8016CD20 169/174 first@00dc reloc=None/None
1 FAIL fn_8016CD20 169/174 first@00dc reloc=None/None
2 FAIL fn_8016CD20 169/174 first@00dc reloc=None/None
3 FAIL fn_8016CD20 169/174 first@00dc reloc=None/None
4 OK fn_8016CD20 174/174
```

## 6ff4-fpr-results.json

```text
0 FAIL fn_80176FF4 59/68 first@00c0 reloc=None/None
1 OK fn_80176FF4 68/68
```

## shadow-member-results.json

```text
0 FAIL fn_80188468 63/89 first@0018 reloc=None/None
1 FAIL fn_80188468 63/89 first@0018 reloc=None/None
2 FAIL fn_80188468 63/89 first@0018 reloc=None/None
3 FAIL fn_80188468 63/89 first@0018 reloc=None/None
4 FAIL fn_80188468 80/89 first@0064 reloc=None/None
5 FAIL fn_80188468 80/89 first@0064 reloc=None/None
```

## shadow-order-results.json

```text
0 FAIL fn_80188468 80/89 first@0064 reloc=None/None
1 FAIL fn_80188468 80/89 first@0064 reloc=None/None
2 FAIL fn_80188468 80/89 first@0064 reloc=None/None
3 FAIL fn_80188468 79/89 first@0064 reloc=None/None
4 FAIL fn_80188468 80/89 first@0064 reloc=None/None
5 FAIL fn_80188468 79/89 first@0064 reloc=None/None
```

## shadow-qual-results.json

```text
0 FAIL fn_80188468 80/89 first@0064 reloc=None/None
1 FAIL fn_80188468 80/89 first@0064 reloc=None/None
2 FAIL fn_80188468 80/89 first@0064 reloc=None/None
3 FAIL fn_80188468 80/89 first@0064 reloc=None/None
4 FAIL fn_80188468 81/89 first@0070 reloc=None/None
5 FAIL fn_80188468 81/89 first@0070 reloc=None/None
6 FAIL fn_80188468 81/89 first@0070 reloc=None/None
7 FAIL fn_80188468 81/89 first@0070 reloc=None/None
```

## fn_80176224 — third additional promotion, 92/92

The copied mode pointer must remain valid for the first two guarded reads. Invalidate it immediately before the third guarded read, read the third value through the original pointer, then perform the unused late touch. Giving the post-virtual-call mode pointer its own local (`mode2`) prevents it from sharing the earlier pointer allocation and restores retail r3 for the reload, compare, and store. The virtual-call signatures remain unchanged.

Progress: 364/368 bytes → 89/92 with the missing copy restored → 92/92 after separating the post-call pointer.

Final gates: strict verify_unit --all `OK fn_80176224 92/92`; asmcheck zero; main.dol SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`; report and dashboard regenerated. configure.py marks Matching and the blocked registry no longer includes this unit.

## Additional saved partial progress

| Unit | Before | Saved production result | Status |
| --- | --- | --- | --- |
| fn_801ae710 | 131/150 | 144/150 | NonMatching |
| player_portal_check | 252/256 bytes | 60/64, 256/256 bytes | NonMatching |

fn_801ae710 uses a pointer to the threshold constant and YZX scale assignments. Its remaining six differences reorder X/Z loads, multiplies, and stores at 0x1a8–0x1c8. player_portal_check now contains the missing pointer copy; its four remaining differences swap the mode-value and combined-result registers at 0x4c, 0x50, 0x6c, and 0x70.

## Follow-up experiments

Each linked JSON stores every candidate score, compiler/verifier result, and complete comparison. Each candidate C++ file and the generating scripts are retained beside it. Families below were isolated stock ProDG tests; no altered build flags, asm, or register pins were used.

| Result archive | Tested | Best numeric score | Exact matches |
| --- | ---: | ---: | ---: |
| [ae710-method-results.json](../runs/candidates/top-five-2026-11-29/ae710-method-results.json) | 12 | 144/150 | 0 |
| [ae710-more-results.json](../runs/candidates/top-five-2026-11-29/ae710-more-results.json) | 36 | 144/150 | 0 |
| [ae710-schedule-results.json](../runs/candidates/top-five-2026-11-29/ae710-schedule-results.json) | 48 | 144/150 | 0 |
| [ae710-expr-results.json](../runs/candidates/top-five-2026-11-29/ae710-expr-results.json) | 54 | 144/150 | 0 |
| [ae710-load-results.json](../runs/candidates/top-five-2026-11-29/ae710-load-results.json) | 72 | 144/150 | 0 |
| [ae710-alias-results.json](../runs/candidates/top-five-2026-11-29/ae710-alias-results.json) | 128 | 144/150 | 0 |
| [ae710-ctor-results.json](../runs/candidates/top-five-2026-11-29/ae710-ctor-results.json) | 24 | size/symbol-count failures | 0 |
| [ae710-frame-results.json](../runs/candidates/top-five-2026-11-29/ae710-frame-results.json) | 24 | size/symbol-count failures | 0 |
| [ae710-reuse-results.json](../runs/candidates/top-five-2026-11-29/ae710-reuse-results.json) | 24 | 144/150 | 0 |
| [ae710-return-results.json](../runs/candidates/top-five-2026-11-29/ae710-return-results.json) | 34 | 144/150 | 0 |
| [ae710-types-results.json](../runs/candidates/top-five-2026-11-29/ae710-types-results.json) | 42 | size/symbol-count failures | 0 |
| [ae710-translate-results.json](../runs/candidates/top-five-2026-11-29/ae710-translate-results.json) | 36 | 144/150 | 0 |
| [mr-next-results.json](../runs/candidates/top-five-2026-11-29/mr-next-results.json) | 46 | 87/92 | 0 |
| [portal-order-results.json](../runs/candidates/top-five-2026-11-29/portal-order-results.json) | 24 | 60/64 | 0 |
| [portal-types-results.json](../runs/candidates/top-five-2026-11-29/portal-types-results.json) | 26 | 58/64 | 0 |
| [portal-touch-results.json](../runs/candidates/top-five-2026-11-29/portal-touch-results.json) | 49 | 60/64 | 0 |
| [portal-life-results.json](../runs/candidates/top-five-2026-11-29/portal-life-results.json) | 15 | 60/64 | 0 |
| [portal-flags-results.json](../runs/candidates/top-five-2026-11-29/portal-flags-results.json) | 19 | 60/64 | 0 |
| [portal-read-results.json](../runs/candidates/top-five-2026-11-29/portal-read-results.json) | 12 | 58/64 | 0 |
| [portal-shared-results.json](../runs/candidates/top-five-2026-11-29/portal-shared-results.json) | 12 | 60/64 | 0 |
| [f762-correct-results.json](../runs/candidates/top-five-2026-11-29/f762-correct-results.json) | 32 | 89/92 | 0 |
| [f762-mode-results.json](../runs/candidates/top-five-2026-11-29/f762-mode-results.json) | 1 | 92/92 | 1 |

Research caution: the broad mr-next matrix deliberately probed pointer substitutions. Candidates that read through the temporary after it was overwritten with an integer value are semantically invalid and were rejected regardless of score. The promoted source only uses the temporary pointer before invalidation and performs the late touch after all guarded reads. No invalid variant was applied to production. The constructor families emitted an extra helper or changed function size and were rejected.


## fn_80176224 source diff

```diff
--- prior production
+++ saved production
@@ -29,8 +29,10 @@
                 v2 = *m2;
             if (v2 != 100) {
                 int v3 = 0;
+                m2 = (int*)v3;
                 if (!isNull)
                     v3 = *m;
+                m2 = (int*)v1;
                 if (v3 != 101) {
                     canTransition = 1;
                 }
@@ -49,9 +51,9 @@
             }
             char* vt = *(char**)(self + 0x260);
             ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 190);
-            mode = *(char**)(self + 0x144);
-            if (HasPtr(mode)) {
-                *(int*)(mode + 0x24) = 1;
+            char* mode2 = *(char**)(self + 0x144);
+            if (HasPtr(mode2)) {
+                *(int*)(mode2 + 0x24) = 1;
             }
         } else {
             char* vt = *(char**)(self + 0x260);
```


### Complete saved C++

```cpp
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A4E8;
int fn_80197078(void* self, const Vec3* pos);

static inline bool HasPtr(const void* p) {
    return p != 0;
}

void fn_80176224(char* self, void* unused, const char* arg2) {
    (void)unused;
    Vec3 pos = *(const Vec3*)(arg2 + 0x24);
    int canTransition = 0;
    int c = fn_80197078(self, &pos);
    int* m2 = (int*)c;
    if (c == 0) {
        int* m = *(int**)(self + 0x144);
        int isNull = (m == 0);
        int v1 = 0;
        m2 = m;
        if (!isNull)
            v1 = *m2;
        if (v1 != 103) {
            int v2 = 0;
            if (!isNull)
                v2 = *m2;
            if (v2 != 100) {
                int v3 = 0;
                m2 = (int*)v3;
                if (!isNull)
                    v3 = *m;
                m2 = (int*)v1;
                if (v3 != 101) {
                    canTransition = 1;
                }
            }
        }
    }

    if (canTransition != 0) {
        float* p512 = *(float**)(self + 0x200);
        int dead = (p512 == 0 || p512[1] <= lbl_8027A4E8);
        typedef void (*VFn)(void*, int);
        if (dead != 0) {
            char* mode = *(char**)(self + 0x144);
            if (HasPtr(mode)) {
                *(int*)(mode + 0x24) = 0;
            }
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 190);
            char* mode2 = *(char**)(self + 0x144);
            if (HasPtr(mode2)) {
                *(int*)(mode2 + 0x24) = 1;
            }
        } else {
            char* vt = *(char**)(self + 0x260);
            ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 103);
        }
    }
}
}
```


### Retail complete disassembly

```asm

build/GJXP51/obj/game/fn_80176224.o:     file format elf32-powerpc


Disassembly of section .text:

00000000 <fn_80176224>:
   0:	94 21 ff e0 	stwu    r1,-32(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	bf c1 00 18 	stmw    r30,24(r1)
   c:	90 01 00 24 	stw     r0,36(r1)
  10:	81 65 00 24 	lwz     r11,36(r5)
  14:	39 21 00 08 	addi    r9,r1,8
    ... (86 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```


### Saved production complete disassembly

```asm

build/GJXP51/src/game/fn_80176224.o:     file format elf32-powerpc


Disassembly of section .text:

00000000 <fn_80176224>:
   0:	94 21 ff e0 	stwu    r1,-32(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	bf c1 00 18 	stmw    r30,24(r1)
   c:	90 01 00 24 	stw     r0,36(r1)
  10:	81 65 00 24 	lwz     r11,36(r5)
  14:	39 21 00 08 	addi    r9,r1,8
    ... (86 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```


## fn_801ae710 source diff

```diff
--- prior production
+++ saved production
@@ -51,6 +51,7 @@
         }
 
         Vec3* pd = &loc.delta;
+        const float* threshold = &lbl_80281368;
         *pd = *pt;
         const Vec3* objPos1 = (const Vec3*)(*(char**)(self + 0x584) + 0x48);
         loc.delta.x -= objPos1->x;
@@ -59,7 +60,7 @@
         loc.delta.y = zero;
 
         float sq = loc.delta.x * loc.delta.x + loc.delta.z * loc.delta.z;
-        bool ok = (sq >= lbl_80281368);
+        bool ok = (sq >= *threshold);
         if (ok) {
             float inv = x_1oversqrt__Ff(sq);
             loc.delta.x *= inv;
@@ -68,8 +69,8 @@
 
         float five = lbl_80281364;
         loc.delta.y *= five;
+        loc.delta.z *= five;
         loc.delta.x *= five;
-        loc.delta.z *= five;
 
         const Vec3* objPos2 = (const Vec3*)(*(char**)(self + 0x584) + 0x48);
         float myY = *(float*)(self + 0x4C);
```


### Complete saved C++

```cpp
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80281358; // 0.4f
extern const float lbl_8028135C; // 0.0f
extern const float lbl_80281360; // -5.0f
extern const float lbl_80281364; // 5.0f
extern const float lbl_80281368; // 1e-25f
extern const float lbl_8028136C; // 0.1f

void fn_801D3518(void* ptr, int a);
char* Player__6CLevelCFi(void* level, int idx);
float fn_800EB5F4(void* target, const Vec3* pos);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3* pos);
float x_1oversqrt__Ff(float x);

void fn_801AE710(char* self, float dt) {
    struct {
        Vec3 targetPos;         // 8(r1)
        int pad0;
        Vec3 delta;             // 24(r1)
        volatile char pad1[16];
    } loc;

    char* phys = *(char**)(self + 0x144);
    float speed = (phys != 0) ? *(float*)(phys + 0x10) : lbl_8028135C;
    if (speed > lbl_80281358) {
        typedef void (*VFn1)(void*, float);
        char* vt = *(char**)(self + 0x260);
        ((VFn1)*(void**)(vt + 0x3AC))(self + *(short*)(vt + 0x3A8), lbl_8028135C);
        fn_801D3518(self + 0x558, 0);
    }

    if (*(unsigned char*)(self + 0x6C) == 0)
        return;

    float zero = lbl_8028135C;
    if (*(float*)(self + 0x590) < zero) {
        *(float*)(self + 0x590) = zero;
        Vec3* pt = &loc.targetPos;
        const float* pneg5 = &lbl_80281360;
        char* player = Player__6CLevelCFi(*(void**)(self + 0x58), 0);
        *pt = *(const Vec3*)(player + 0x48);

        if (fn_800EB5F4(*(void**)(self + 0x584), pt) < *pneg5) {
            loc.targetPos.y = *(float*)(self + 0x4C);
            SetPosition__6CActorFRC7vector3(self, pt);
            return;
        }

        Vec3* pd = &loc.delta;
        const float* threshold = &lbl_80281368;
        *pd = *pt;
        const Vec3* objPos1 = (const Vec3*)(*(char**)(self + 0x584) + 0x48);
        loc.delta.x -= objPos1->x;
        loc.delta.y -= objPos1->y;
        loc.delta.z -= objPos1->z;
        loc.delta.y = zero;

        float sq = loc.delta.x * loc.delta.x + loc.delta.z * loc.delta.z;
        bool ok = (sq >= *threshold);
        if (ok) {
            float inv = x_1oversqrt__Ff(sq);
            loc.delta.x *= inv;
            loc.delta.z *= inv;
        }

        float five = lbl_80281364;
        loc.delta.y *= five;
        loc.delta.z *= five;
        loc.delta.x *= five;

        const Vec3* objPos2 = (const Vec3*)(*(char**)(self + 0x584) + 0x48);
        float myY = *(float*)(self + 0x4C);
        loc.delta.x += objPos2->x;
        loc.delta.y += objPos2->y;
        loc.delta.z += objPos2->z;
        loc.delta.y = myY;

        SetPosition__6CActorFRC7vector3(self, pd);
    } else {
        *(float*)(self + 0x590) += dt;
        if (*(float*)(self + 0x590) > lbl_8028136C) {
            typedef void (*VFn2)(void*, int);
            char* vt = *(char**)(self + 0x260);
            ((VFn2)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 22);
        }
    }
}
}
```


### Retail complete disassembly

```asm

build/GJXP51/obj/game/fn_801ae710.o:     file format elf32-powerpc


Disassembly of section .text:

00000000 <fn_801AE710>:
   0:	94 21 ff a8 	stwu    r1,-88(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db c1 00 48 	stfd    f30,72(r1)
   c:	db e1 00 50 	stfd    f31,80(r1)
  10:	bf a1 00 3c 	stmw    r29,60(r1)
  14:	90 01 00 5c 	stw     r0,92(r1)
    ... (144 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```


### Saved production complete disassembly

```asm

build/GJXP51/src/game/fn_801ae710.o:     file format elf32-powerpc


Disassembly of section .text:

00000000 <fn_801AE710>:
   0:	94 21 ff a8 	stwu    r1,-88(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db c1 00 48 	stfd    f30,72(r1)
   c:	db e1 00 50 	stfd    f31,80(r1)
  10:	bf a1 00 3c 	stmw    r29,60(r1)
  14:	90 01 00 5c 	stw     r0,92(r1)
    ... (144 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```


## player_portal_check source diff

```diff
--- prior production
+++ saved production
@@ -8,23 +8,27 @@
 
 static inline int IsSpecialMode(char* self) {
     int ret = 0;
-    if (fn_80178218(self) != 0) {
+    int c = fn_80178218(self);
+ int* m2 = (int*)c;
+ if (c != 0) {
         ret = 1;
     } else {
         int* m = *(int**)(self + 0x144);
-        int either = 0;
-        int v1 = 0;
-        int isNull = (m == 0);
-        int* m2 = m;
+int v1 = 0;
+m2 = m;
+int either = 0;
+int isNull = (m == 0);
         if (!isNull)
             v1 = *m2;
         if (v1 == 63) {
             either = 1;
         } else {
             int v2 = 0;
+ m2 = (int*)v2;
             if (!isNull)
                 v2 = *m;
-            if (v2 == 64)
+            m2 = (int*)v1;
+ if (v2 == 64)
                 either = 1;
         }
         if (either != 0)
```


### Complete saved C++

```cpp
extern "C" {
extern const float lbl_8027C138;
extern const float lbl_8027C13C;
extern const float lbl_8027C140;

int fn_80178218(void* self);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline int IsSpecialMode(char* self) {
    int ret = 0;
    int c = fn_80178218(self);
    int* m2 = (int*)c;
    if (c != 0) {
        ret = 1;
    } else {
        int* m = *(int**)(self + 0x144);
        int v1 = 0;
        m2 = m;
        int either = 0;
        int isNull = (m == 0);
        if (!isNull)
            v1 = *m2;
        if (v1 == 63) {
            either = 1;
        } else {
            int v2 = 0;
            m2 = (int*)v2;
            if (!isNull)
                v2 = *m;
            m2 = (int*)v1;
            if (v2 == 64)
                either = 1;
        }
        if (either != 0)
            ret = 1;
    }
    return ret;
}

void fn_8018338C(char* self, float arg) {
    if (IsSpecialMode(self) != 0) {
        if (arg <= lbl_8027C138) {
            *(float*)(self + 0x830) = lbl_8027C13C;
        } else {
            *(float*)(self + 0x830) = arg;
        }
        float tmp[3];
        tmp[0] = lbl_8027C140;
        float v = max__H1Zf_5x_stdRCX01T1_RCX01(*(float*)(self + 0x828), tmp[0]);
        *(float*)(self + 0x828) = v;
        float limit = *(float*)(self + 0x830);
        if (v < limit) {
            do {
                v += v;
            } while (v < limit);
            *(float*)(self + 0x828) = v;
        }
    }
}
}
```


### Retail complete disassembly

```asm

build/GJXP51/obj/game/player_portal_check.o:     file format elf32-powerpc


Disassembly of section .text:

00000000 <fn_8018338C>:
   0:	94 21 ff d8 	stwu    r1,-40(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 20 	stfd    f31,32(r1)
   c:	bf c1 00 18 	stmw    r30,24(r1)
  10:	90 01 00 2c 	stw     r0,44(r1)
  14:	7c 7f 1b 78 	mr      r31,r3
    ... (58 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```


### Saved production complete disassembly

```asm

build/GJXP51/src/game/player_portal_check.o:     file format elf32-powerpc


Disassembly of section .text:

00000000 <fn_8018338C>:
   0:	94 21 ff d8 	stwu    r1,-40(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 20 	stfd    f31,32(r1)
   c:	bf c1 00 18 	stmw    r30,24(r1)
  10:	90 01 00 2c 	stw     r0,44(r1)
  14:	7c 7f 1b 78 	mr      r31,r3
    ... (58 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```
