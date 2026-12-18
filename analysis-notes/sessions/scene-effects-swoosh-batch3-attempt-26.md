# CSounds attempt 26

Neon, both explicit union conversions reference `lbl_802620B0` but change frame and code generation; neither matches. The earlier implicit-conversion candidate remains best at 108/110 with the two constant relocations outstanding. Scratch candidates use diagnostic `-mps-float`, and no integration or promotion was performed.

Configure scopes `-mps-float` per object for the Matching view group; the current sound suite is NonMatching with stock `-O2 -G0` flags. `sym_fixups.json` maps symbol names per object via `tools/symfix.py`; it does not by itself establish the placement of a compiler-generated section constant. The sound suite currently owns only `.text` 0x80080610–0x800ABACC. The compiler playbook records a precedent for owning exactly the 8-byte bias range in the split and checking matching `.rodata` bytes, followed by the DOL hash gate. Its applicability here depends on actual shared-data ownership and a tested split/link; it is not proven by this experiment.

Stock-flag differences below are entirely frame size and save/restore offsets: 10 words in fn_80080610 and 8 in the microphone function. Both retain their instruction order and non-frame instructions. Diagnostic flag use remains evidence for a possible per-object setting, not a production configuration change.

## Attempt 26 targeted results

```text
26-union-hi OK fn_80080610 81/81
26-union-hi OK FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 123/123
26-union-hi FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 93/110 first@0400 reloc=None/None
26-union-lo OK fn_80080610 81/81
26-union-lo OK FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 123/123
26-union-lo FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 91/110 first@0400 reloc=None/None
```

## Full 55-function check for union-hi

```text
OK fn_80080610 81/81
OK fn_80080754 50/50
OK FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO 123/123
FAIL IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel 93/110 first@0400 reloc=None/None
OK fn_80080BC0 89/89
OK fn_80080D24 20/20
OK fn_80080D74 19/19
OK fn_80080DC0 26/26
OK fn_80080E28 35/35
OK fn_80080EB4 35/35
OK fn_80080F40 22/22
OK fn_80080F98 30/30
OK fn_80081010 30/30
OK fn_80081088 31/31
OK fn_80081104 17/17
OK fn_80081148 15/15
OK fn_80081184 16/16
OK fn_800811C4 16/16
OK fn_80081204 16/16
OK fn_80081244 27/27
OK fn_800812B0 27/27
OK fn_8008131C 31/31
OK fn_80081398 42/42
OK fn_80081440 42/42
OK fn_800814E8 36/36
OK fn_80081578 36/36
OK fn_80081608 36/36
OK fn_80081698 36/36
OK fn_80081728 38/38
OK fn_800817C0 38/38
OK fn_80081858 38/38
OK fn_800818F0 38/38
OK fn_80081988 32/32
OK fn_80081A08 32/32
OK fn_80081A88 47/47
OK fn_80081B44 47/47
OK fn_80081C00 32/32
OK fn_80081C80 32/32
OK fn_80081D00 7/7
OK fn_80081D1C 37/37
OK fn_80081DB0 38/38
OK fn_80081E48 32/32
OK CSounds::SetOffset 42/42
OK fn_80081F70 31/31
OK fn_80081FEC 38/38
OK fn_80082084 38/38
OK CSounds::SetPosition 29/29
OK fn_80082190 38/38
OK fn_80082228 32/32
OK fn_800822A8 8/8
OK fn_800822C8 38/38
OK fn_80082360 18/18
OK GetListenerPosition__7CSoundsFv 26/26
OK IsSoundSuppressed__7CSoundsFv 6/6
OK CSounds::UnSuppressSound 3/3
```

## fn_80080610

```diff
--- retail
+++ 25-dist-late-ref-stock-fixed.o
@@ -1,21 +1,23 @@
-stwu    r1,-56(r1)
+stwu    r1,-40(r1)
 mflr    r0
-stfd    f30,40(r1)
-stfd    f31,48(r1)
-stw     r31,36(r1)
-stw     r0,60(r1)
+stfd    f30,24(r1)
+stfd    f31,32(r1)
+stw     r31,20(r1)
+stw     r0,44(r1)
 mr      r31,r4
 fmr     f31,f1
 fmr     f30,f2
 cmpwi   r5,1
-bne     c8 <fn_80080610+0xc8>
+bne     f0 <fn_80080610+0xf0>
+28: R_PPC_REL14	.text+0xc8
 lwz     r3,20(r31)
 li      r4,3
 addi    r5,r1,8
 bl      38 <fn_80080610+0x38>
 38: R_PPC_REL24	fn_8013B590
 cmpwi   r3,0
-bne     ac <fn_80080610+0xac>
+bne     ec <fn_80080610+0xec>
+40: R_PPC_REL14	.text+0xac
 lfs     f0,8(r1)
 lis     r9,0
 4a: R_PPC_ADDR16_HA	lbl_80262060
@@ -24,13 +26,15 @@
 fadds   f0,f0,f31
 stfs    f0,8(r1)
 fcmpu   cr0,f0,f13
-bgt     70 <fn_80080610+0x70>
+bgt     cc <fn_80080610+0xcc>
+5c: R_PPC_REL14	.text+0x70
 lis     r9,0
 62: R_PPC_ADDR16_HA	lbl_80262064
 lfs     f13,0(r9)
 66: R_PPC_ADDR16_LO	lbl_80262064
 fcmpu   cr0,f0,f13
-bge     74 <fn_80080610+0x74>
+bge     e0 <fn_80080610+0xe0>
+6c: R_PPC_REL14	.text+0x74
 stfs    f13,8(r1)
 lwz     r3,20(r31)
 fmr     f2,f30
@@ -39,7 +43,8 @@
 bl      84 <fn_80080610+0x84>
 84: R_PPC_REL24	fn_8013B524
 cmpwi   r3,0
-beq     124 <fn_80080610+0x124>
+beq     1b0 <fn_80080754+0x6c>
+8c: R_PPC_REL14	.text+0x124
 lis     r9,0
 92: R_PPC_ADDR16_HA	_g_Game
 lis     r4,0
@@ -51,7 +56,8 @@
 crclr   4*cr1+eq
 bl      a4 <fn_80080610+0xa4>
 a4: R_PPC_REL24	LogWarning__5CGameFPCce
-b       124 <fn_80080610+0x124>
+b       1cc <fn_80080754+0x88>
+a8: R_PPC_REL24	.text+0x124
 lis     r9,0
 ae: R_PPC_ADDR16_HA	_g_Game
 lis     r4,0
@@ -63,20 +69,23 @@
 crclr   4*cr1+eq
 bl      c0 <fn_80080610+0xc0>
 c0: R_PPC_REL24	LogWarning__5CGameFPCce
-b       124 <fn_80080610+0x124>
+b       1e8 <fn_80080754+0xa4>
+c4: R_PPC_REL24	.text+0x124
 lis     r9,0
 ca: R_PPC_ADDR16_HA	lbl_80262060
 stfs    f31,8(r1)
 lfs     f0,0(r9)
 d2: R_PPC_ADDR16_LO	lbl_80262060
 fcmpu   cr0,f31,f0
-bgt     ec <fn_80080610+0xec>
+bgt     1c4 <fn_80080754+0x80>
+d8: R_PPC_REL14	.text+0xec
 lis     r9,0
 de: R_PPC_ADDR16_HA	lbl_80262064
 lfs     f0,0(r9)
 e2: R_PPC_ADDR16_LO	lbl_80262064
 fcmpu   cr0,f31,f0
-bge     f0 <fn_80080610+0xf0>
+bge     1d8 <fn_80080754+0x94>
+e8: R_PPC_REL14	.text+0xf0
 stfs    f0,8(r1)
 lwz     r3,20(r31)
 fmr     f2,f30
@@ -85,7 +94,8 @@
 bl      100 <fn_80080610+0x100>
 100: R_PPC_REL24	fn_8013B524
 cmpwi   r3,0
-beq     124 <fn_80080610+0x124>
+beq     22c <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x20>
+108: R_PPC_REL14	.text+0x124
 lis     r9,0
 10e: R_PPC_ADDR16_HA	_g_Game
 lis     r4,0
@@ -98,10 +108,10 @@
 bl      120 <fn_80080610+0x120>
 120: R_PPC_REL24	LogWarning__5CGameFPCce
 li      r3,1
-lwz     r0,60(r1)
+lwz     r0,44(r1)
 mtlr    r0
-lwz     r31,36(r1)
-lfd     f30,40(r1)
-lfd     f31,48(r1)
-addi    r1,r1,56
+lwz     r31,20(r1)
+lfd     f30,24(r1)
+lfd     f31,32(r1)
+addi    r1,r1,40
 blr
```
## FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO

```diff
--- retail
+++ 25-dist-late-ref-stock-fixed.o
@@ -1,15 +1,16 @@
-stwu    r1,-80(r1)
+stwu    r1,-72(r1)
 mflr    r0
-stfd    f31,72(r1)
-stmw    r27,52(r1)
-stw     r0,84(r1)
+stfd    f31,64(r1)
+stmw    r27,44(r1)
+stw     r0,76(r1)
 mr      r30,r4
 mr      r27,r5
 mr      r3,r30
 bl      22c <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x20>
 22c: R_PPC_REL24	MicrophoneCount__6CLevelCFv
 cmpwi   r3,1
-ble     3e0 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x1d4>
+ble     614 <fn_80080BC0+0x64>
+234: R_PPC_REL14	.text+0x3e0
 lfs     f0,0(r27)
 lis     r11,0
 23e: R_PPC_ADDR16_HA	lbl_802620A8
@@ -24,7 +25,8 @@
 stfs    f12,4(r9)
 stfs    f13,8(r9)
 mr      r28,r9
-b       2cc <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0xc0>
+b       534 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x13c>
+268: R_PPC_REL24	.text+0x2cc
 mr      r3,r30
 mr      r4,r31
 bl      274 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x68>
@@ -46,7 +48,8 @@
 stfs    f12,32(r1)
 fmadds  f0,f12,f12,f0
 fcmpu   cr0,f0,f31
-bge     2c8 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0xbc>
+bge     584 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x18c>
+2bc: R_PPC_REL14	.text+0x2c8
 fmr     f31,f0
 mr      r29,r3
 addi    r31,r31,1
@@ -54,23 +57,28 @@
 bl      2d0 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0xc4>
 2d0: R_PPC_REL24	MicrophoneCount__6CLevelCFv
 cmpw    r31,r3
-blt     26c <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x60>
+blt     544 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x14c>
+2d8: R_PPC_REL14	.text+0x26c
 cmpwi   r29,0
-beq     3e0 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x1d4>
+beq     6c0 <fn_80080BC0+0x110>
+2e0: R_PPC_REL14	.text+0x3e0
 lbz     r0,50(r29)
 cmpwi   r0,0
-beq     334 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x128>
+beq     620 <fn_80080BC0+0x70>
+2ec: R_PPC_REL14	.text+0x334
 lwz     r9,608(r29)
 lwz     r3,124(r29)
 lha     r0,776(r9)
 addi    r30,r9,776
 cmpwi   r3,0
 add     r31,r29,r0
-beq     318 <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x10c>
+beq     620 <fn_80080BC0+0x70>
+308: R_PPC_REL14	.text+0x318
 bl      30c <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x100>
 30c: R_PPC_REL24	Refresh__6CActorCFv
 mr      r4,r3
-b       31c <FindSoundVirtualMicrophone__7CSoundsFPC6CLevelR18AAA_SOURCE_3D_INFO+0x110>
+b       630 <fn_80080BC0+0x80>
+314: R_PPC_REL24	.text+0x31c
 li      r4,0
 lwz     r0,4(r30)
 mr      r3,r31
@@ -121,9 +129,9 @@
 stfs    f13,0(r27)
 stfs    f0,8(r27)
 stfs    f12,4(r27)
-lwz     r0,84(r1)
+lwz     r0,76(r1)
 mtlr    r0
-lmw     r27,52(r1)
-lfd     f31,72(r1)
-addi    r1,r1,80
+lmw     r27,44(r1)
+lfd     f31,64(r1)
+addi    r1,r1,72
 blr
```
## IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel

```diff
--- retail
+++ 26-union-hi-fixed.o
@@ -1,35 +1,41 @@
 stwu    r1,-192(r1)
 mflr    r0
-stmw    r29,180(r1)
+stmw    r27,172(r1)
 stw     r0,196(r1)
 mr      r30,r3
-mr      r29,r4
-lwz     r9,0(r29)
+mr      r27,r4
+lwz     r9,0(r27)
 li      r3,0
 lwz     r0,12(r30)
 cmpw    r9,r0
-beq     59c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x1a4>
+beq     9bc <fn_80080F98+0x34>
+420: R_PPC_REL14	.text+0x59c
 lha     r0,14(r9)
 cmpwi   r0,0
-ble     44c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x54>
+ble     878 <fn_80080E28+0x60>
+42c: R_PPC_REL14	.text+0x44c
 cmpwi   r5,0
 li      r3,1
-beq     59c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x1a4>
+beq     9d4 <fn_80080F98+0x4c>
+438: R_PPC_REL14	.text+0x59c
 mr      r3,r5
 bl      440 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x48>
 440: R_PPC_REL24	MicrophoneCount__6CLevelCFv
 cmpwi   r3,1
-ble     454 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x5c>
+ble     89c <fn_80080E28+0x84>
+448: R_PPC_REL14	.text+0x454
 li      r3,1
-b       59c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x1a4>
+b       9ec <fn_80080F98+0x64>
+450: R_PPC_REL24	.text+0x59c
 cmpwi   r3,0
-ble     574 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x17c>
+ble     9cc <fn_80080F98+0x44>
+458: R_PPC_REL14	.text+0x574
 addi    r31,r1,40
 mr      r4,r30
 addi    r30,r1,8
 mr      r3,r31
-bl      46c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x74>
-46c: R_PPC_REL24	GetListenerPosition__7CSoundsFv
+bl      2204 <fn_8009F2AC>
+46c: R_PPC_REL24	.text+0x1d98
 lwz     r11,40(r1)
 li      r4,0
 lwz     r9,4(r31)
@@ -38,20 +44,22 @@
 stw     r11,8(r1)
 stw     r0,8(r30)
 stw     r9,4(r30)
-lwz     r9,0(r29)
+lwz     r9,0(r27)
 lwz     r3,20(r9)
 bl      498 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0xa0>
 498: R_PPC_REL24	AAA_Get3DParameterModulatorValue
 cmpwi   r3,-320
-beq     4c0 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0xc8>
+beq     960 <fn_80080F40+0x30>
+4a0: R_PPC_REL14	.text+0x4c0
 lfs     f0,56(r1)
 lfs     f13,60(r1)
 lfs     f12,64(r1)
 stfs    f0,24(r1)
 stfs    f13,28(r1)
 stfs    f12,32(r1)
-b       514 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x11c>
-lwz     r9,0(r29)
+b       9d0 <fn_80080F98+0x48>
+4bc: R_PPC_REL24	.text+0x514
+lwz     r9,0(r27)
 addi    r10,r1,24
 lfs     f11,0(r9)
 addi    r11,r9,28
@@ -72,34 +80,37 @@
 stw     r0,24(r1)
 stw     r9,8(r10)
 stw     r11,4(r10)
-lwz     r10,0(r29)
-lis     r8,17200
+lwz     r11,0(r27)
+lis     r28,17200
 lis     r9,0
 51e: R_PPC_ADDR16_HA	lbl_802620B0
-lha     r0,14(r10)
-lfd     f11,0(r9)
-526: R_PPC_ADDR16_LO	lbl_802620B0
-xoris   r0,r0,32768
 lfs     f12,24(r1)
-stw     r0,172(r1)
+lha     r0,14(r11)
+lfd     f0,0(r9)
+52a: R_PPC_ADDR16_LO	lbl_802620B0
+xoris   r29,r0,32768
 lfs     f13,8(r1)
-stw     r8,168(r1)
+stw     r28,160(r1)
+stw     r29,164(r1)
 fsubs   f13,f13,f12
-lfd     f0,168(r1)
+lfd     f11,160(r1)
 fmuls   f12,f13,f13
-fsub    f0,f0,f11
+fsub    f0,f11,f0
 frsp    f0,f0
 fmuls   f11,f0,f0
 fcmpu   cr0,f12,f11
-bgt     574 <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x17c>
+bgt     acc <fn_80081088+0x54>
+558: R_PPC_REL14	.text+0x574
 lfs     f0,8(r30)
 lfs     f13,32(r1)
 fsubs   f0,f0,f13
 fmadds  f12,f0,f0,f12
 fcmpu   cr0,f12,f11
-ble     57c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x184>
+ble     aec <fn_80081088+0x74>
+570: R_PPC_REL14	.text+0x57c
 li      r3,0
-b       59c <IsSoundWithinDistance__7CSoundsFRPQ27CSounds10CSoundListP6CLevel+0x1a4>
+b       b14 <fn_80081104+0x20>
+578: R_PPC_REL24	.text+0x59c
 lfs     f0,4(r30)
 lfs     f13,28(r1)
 fsubs   f0,f0,f13
@@ -110,6 +121,6 @@
 clrlwi  r3,r3,31
 lwz     r0,196(r1)
 mtlr    r0
-lmw     r29,180(r1)
+lmw     r27,172(r1)
 addi    r1,r1,192
 blr
```

Reproducible candidate files and `probe26.py` / `recheck26.py` are in `analysis-notes/work/scene-effects-swoosh-batch1/`.
