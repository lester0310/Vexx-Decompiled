# fn_80194ca0 struct and word-copy experiments — 2026-11-16

Production baseline: NonMatching, 31/38; first mismatch 0x60. Stock SN ProDG 3.9.3, `-O2 -G0`, C++ compilation; relocation-aware comparison against `build/GJXP51/obj/game/fn_80194ca0.o`. No candidate was promoted. These casts are diagnostic and require aliasing and semantic review before any adoption.

Both current production and retail objects store X, Z, Y. Their register assignments differ; the claim that current output stores X, Y, Z is incorrect.

## Retail copy sequence

```asm
  60:	81 61 00 18 	lwz     r11,24(r1)
  64:	39 5d 00 1c 	addi    r10,r29,28
  68:	80 1e 00 08 	lwz     r0,8(r30)
  6c:	39 00 00 24 	li      r8,36
  70:	81 3e 00 04 	lwz     r9,4(r30)
  74:	91 7d 00 1c 	stw     r11,28(r29)
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## Production copy sequence

```asm
  60:	81 41 00 18 	lwz     r10,24(r1)
  64:	39 3d 00 1c 	addi    r9,r29,28
  68:	81 7e 00 08 	lwz     r11,8(r30)
  6c:	39 00 00 24 	li      r8,36
  70:	80 1e 00 04 	lwz     r0,4(r30)
  74:	91 5d 00 1c 	stw     r10,28(r29)
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## u1

Verifier: `FAIL fn_80194CA0 31/38 first@0060 reloc=None/None`.

```diff
--- src/game/fn_80194ca0.cpp	2026-11-15 02:32:22.723533469 -0600
+++ /tmp/rea-union/u1.cpp	2026-11-16 15:02:47.089444743 -0600
@@ -18,8 +18,8 @@
 
     char* phys = *(char**)(self + 0x114);
     vector3 dir = WorldDirection__6CActorCFRC7vector3(self, *pv);
-    vector3* pDest = (vector3*)(phys + 0x1c);
-    *pDest = dir;
+    struct Words { int x,y,z; };
+    *(Words*)(phys + 0x1c) = *(Words*)&dir;
     *(int*)(self + 0xa6c) = 0x24;
 }
 }
```

```asm
  60:	81 41 00 18 	lwz     r10,24(r1)
  64:	39 3d 00 1c 	addi    r9,r29,28
  68:	81 7e 00 08 	lwz     r11,8(r30)
  6c:	39 00 00 24 	li      r8,36
  70:	80 1e 00 04 	lwz     r0,4(r30)
  74:	91 5d 00 1c 	stw     r10,28(r29)
    ... (4 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## u2

Verifier: `FAIL fn_80194CA0 31/38 first@0060 reloc=None/None`.

```diff
--- src/game/fn_80194ca0.cpp	2026-11-15 02:32:22.723533469 -0600
+++ /tmp/rea-union/u2.cpp	2026-11-16 15:02:47.089499444 -0600
@@ -18,8 +18,10 @@
 
     char* phys = *(char**)(self + 0x114);
     vector3 dir = WorldDirection__6CActorCFRC7vector3(self, *pv);
-    vector3* pDest = (vector3*)(phys + 0x1c);
-    *pDest = dir;
+    struct Words { int x,y,z; };
+    Words* src = (Words*)&dir;
+    Words* dst = (Words*)(phys + 0x1c);
+    *dst = *src;
     *(int*)(self + 0xa6c) = 0x24;
 }
 }
```

```asm
  60:	81 41 00 18 	lwz     r10,24(r1)
  64:	39 3d 00 1c 	addi    r9,r29,28
  68:	81 7e 00 08 	lwz     r11,8(r30)
  6c:	39 00 00 24 	li      r8,36
  70:	80 1e 00 04 	lwz     r0,4(r30)
  74:	91 5d 00 1c 	stw     r10,28(r29)
    ... (4 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## u3

Verifier: `FAIL fn_80194CA0 29/38 first@0060 reloc=None/None`.

```diff
--- src/game/fn_80194ca0.cpp	2026-11-15 02:32:22.723533469 -0600
+++ /tmp/rea-union/u3.cpp	2026-11-16 15:02:47.089648361 -0600
@@ -18,8 +18,9 @@
 
     char* phys = *(char**)(self + 0x114);
     vector3 dir = WorldDirection__6CActorCFRC7vector3(self, *pv);
-    vector3* pDest = (vector3*)(phys + 0x1c);
-    *pDest = dir;
+    unsigned int* src = (unsigned int*)&dir;
+    unsigned int* dst = (unsigned int*)(phys + 0x1c);
+    dst[0] = src[0]; dst[2] = src[2]; dst[1] = src[1];
     *(int*)(self + 0xa6c) = 0x24;
 }
 }
```

```asm
  60:	81 21 00 18 	lwz     r9,24(r1)
  64:	39 7d 00 1c 	addi    r11,r29,28
  68:	39 40 00 24 	li      r10,36
  6c:	91 3d 00 1c 	stw     r9,28(r29)
  70:	80 1e 00 08 	lwz     r0,8(r30)
  74:	90 0b 00 08 	stw     r0,8(r11)
    ... (4 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

Temporary candidates are under `/tmp/rea-union`; that directory may be deleted by the system. Promotion requires exact relocation-aware verification, source compliance, asmcheck, DOL SHA-1, and dashboard regeneration.
