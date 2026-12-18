# Ghost stack slot candidates — fn_80161d70

Four candidates compiled with stock ProDG `-O2 -G0`; all scored 57/70 and retained the 0x30-byte frame. No candidate was promoted. The struct/double conversion changes conversion precision and is diagnostic only. Retail 0x38 frame and isolated rodata split findings are documented in [prior investigation](2026-11-16-constant-ownership.md).

## dead_if

`FAIL fn_80161D70 57/70 first@0000 reloc=None/None`

```diff
--- src/game/fn_80161d70.cpp	2026-11-12 01:26:28.575304901 -0600
+++ /tmp/argon-ghost/dead_if.cpp	2026-11-16 15:12:21.212448650 -0600
@@ -20,6 +20,7 @@
 void fn_800D3F98(void*, float);
 
 void fn_80161D70(void* self, void* owner, void* actor) {
+    if (0) { double ghost = static_cast<double>((int)self); (void)ghost; }
     (void)self;
     void* widget;
     if (actor != 0) {
```

```asm
00000000 <fn_80161D70>:
   0:	94 21 ff d0 	stwu    r1,-48(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 28 	stfd    f31,40(r1)
   c:	bf a1 00 1c 	stmw    r29,28(r1)
  10:	90 01 00 34 	stw     r0,52(r1)
  14:	7c 9d 23 78 	mr      r29,r4
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## dead_ternary

`FAIL fn_80161D70 57/70 first@0000 reloc=None/None`

```diff
--- src/game/fn_80161d70.cpp	2026-11-12 01:26:28.575304901 -0600
+++ /tmp/argon-ghost/dead_ternary.cpp	2026-11-16 15:12:21.212501369 -0600
@@ -64,7 +64,7 @@
     }
 
     char* text = static_cast<char*>(fn_800F07F0(widget));
-    delay = delay + static_cast<float>(x_strlen__FPCc(text)) / lbl_80276528;
+    delay = delay + (1 ? static_cast<float>(x_strlen__FPCc(text)) : static_cast<float>(reinterpret_cast<int>(self))) / lbl_80276528;
     fn_800D3F98(owner, delay);
 }
 }
```

```asm
00000000 <fn_80161D70>:
   0:	94 21 ff d0 	stwu    r1,-48(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 28 	stfd    f31,40(r1)
   c:	bf a1 00 1c 	stmw    r29,28(r1)
  10:	90 01 00 34 	stw     r0,52(r1)
  14:	7c 9d 23 78 	mr      r29,r4
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## struct_double

`FAIL fn_80161D70 57/70 first@0000 reloc=None/None`

```diff
--- src/game/fn_80161d70.cpp	2026-11-12 01:26:28.575304901 -0600
+++ /tmp/argon-ghost/struct_double.cpp	2026-11-16 15:12:21.212578507 -0600
@@ -19,6 +19,7 @@
 int x_strlen__FPCc(const char*);
 void fn_800D3F98(void*, float);
 
+struct Ghost { double value; Ghost(double x) : value(x) {} };
 void fn_80161D70(void* self, void* owner, void* actor) {
     (void)self;
     void* widget;
@@ -64,7 +65,7 @@
     }
 
     char* text = static_cast<char*>(fn_800F07F0(widget));
-    delay = delay + static_cast<float>(x_strlen__FPCc(text)) / lbl_80276528;
+    delay = delay + static_cast<float>(Ghost(static_cast<double>(x_strlen__FPCc(text))).value) / lbl_80276528;
     fn_800D3F98(owner, delay);
 }
 }
```

```asm
00000000 <fn_80161D70>:
   0:	94 21 ff d0 	stwu    r1,-48(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 28 	stfd    f31,40(r1)
   c:	bf a1 00 1c 	stmw    r29,28(r1)
  10:	90 01 00 34 	stw     r0,52(r1)
  14:	7c 9d 23 78 	mr      r29,r4
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## inline_double

`FAIL fn_80161D70 57/70 first@0000 reloc=None/None`

```diff
--- src/game/fn_80161d70.cpp	2026-11-12 01:26:28.575304901 -0600
+++ /tmp/argon-ghost/inline_double.cpp	2026-11-16 15:12:21.212700338 -0600
@@ -19,6 +19,7 @@
 int x_strlen__FPCc(const char*);
 void fn_800D3F98(void*, float);
 
+inline double convert_int(int x) { return static_cast<double>(x); }
 void fn_80161D70(void* self, void* owner, void* actor) {
     (void)self;
     void* widget;
@@ -64,7 +65,7 @@
     }
 
     char* text = static_cast<char*>(fn_800F07F0(widget));
-    delay = delay + static_cast<float>(x_strlen__FPCc(text)) / lbl_80276528;
+    delay = delay + static_cast<float>(convert_int(x_strlen__FPCc(text))) / lbl_80276528;
     fn_800D3F98(owner, delay);
 }
 }
```

```asm
00000000 <fn_80161D70>:
   0:	94 21 ff d0 	stwu    r1,-48(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 28 	stfd    f31,40(r1)
   c:	bf a1 00 1c 	stmw    r29,28(r1)
  10:	90 01 00 34 	stw     r0,52(r1)
  14:	7c 9d 23 78 	mr      r29,r4
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

## Retail prologue

```asm
00000000 <fn_80161D70>:
   0:	94 21 ff c8 	stwu    r1,-56(r1)
   4:	7c 08 02 a6 	mflr    r0
   8:	db e1 00 30 	stfd    f31,48(r1)
   c:	bf a1 00 24 	stmw    r29,36(r1)
  10:	90 01 00 3c 	stw     r0,60(r1)
  14:	7c 9d 23 78 	mr      r29,r4
    ... (4 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```
