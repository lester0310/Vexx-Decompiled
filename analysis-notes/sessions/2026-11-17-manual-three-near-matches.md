# Manual near-match tests

Stock ProDG 3.9.3, -O2 -G0, followed by tools/verify_unit.py with --all on each candidate object. All three production baselines were recompiled. No model generated candidates in this run.

All 78 variants compiled. None improved the strict score. No production edits or promotions were made.

## fn_801b49c8

Moving the argument declarations, extracting an inline dispatch helper, and deriving command 6 from the known input 8 all reproduced the same first mismatch.

### Representative source diff

```diff
--- production
+++ dispatch2_0
@@ -1,3 +1,15 @@
+static inline void dispatch(int cmd, char* p, void* val) {
+        struct VMethod1 {
+            short delta;
+            short dummy;
+            void (*fn)(void*, int, void*, void*);
+        };
+        char* vtable = *(char**)(p + 0x260);
+        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
+        short offset1 = m1->delta;
+        char* target1 = p + offset1;
+        m1->fn(target1, cmd, p, val);
+}
 extern "C" {
 extern void* lbl_802A7C20;
 void* Player__6CLevelCFi(void*, int);
@@ -11,18 +23,9 @@
         void* val = lbl_802A7C20;
         *(int*)(player + 0xA5C) = 0x7FFFFFFF;
 
-        struct VMethod1 {
-            short delta;
-            short dummy;
-            void (*fn)(void*, int, void*, void*);
-        };
+        dispatch(6, p, val);
+
         char* vtable = *(char**)(p + 0x260);
-        VMethod1* m1 = (VMethod1*)(vtable + 0x68);
-        short offset1 = m1->delta;
-        char* target1 = p + offset1;
-        m1->fn(target1, 6, p, val);
-
-        vtable = *(char**)(p + 0x260);
         typedef void (*VFunc2)(void*);
         VFunc2 vfunc2 = *(VFunc2*)(vtable + 0x3A4);
         short offset2 = *(short*)(vtable + 0x3A0);
```

Retail

```asm
00000038 <fn_801B49C8+0x38>:
  38:	90 03 0a 5c 	stw     r0,2652(r3)
  3c:	38 80 00 06 	li      r4,6
  40:	7f e5 fb 78 	mr      r5,r31
  44:	81 3f 02 60 	lwz     r9,608(r31)
  48:	80 09 00 6c 	lwz     r0,108(r9)
```

Production baseline

```asm
00000038 <fn_801B49C8+0x38>:
  38:	90 03 0a 5c 	stw     r0,2652(r3)
  3c:	7f e5 fb 78 	mr      r5,r31
  40:	38 80 00 06 	li      r4,6
  44:	81 3f 02 60 	lwz     r9,608(r31)
  48:	80 09 00 6c 	lwz     r0,108(r9)
```

dispatch2_0

```asm
00000038 <fn_801B49C8+0x38>:
  38:	90 03 0a 5c 	stw     r0,2652(r3)
  3c:	7f e5 fb 78 	mr      r5,r31
  40:	38 80 00 06 	li      r4,6
  44:	81 3f 02 60 	lwz     r9,608(r31)
  48:	80 09 00 6c 	lwz     r0,108(r9)
```

### Strict verifier results

```text
fn_801b49c8 baseline FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args0_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args0_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args0_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args1_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args1_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args1_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args2_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args2_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args2_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args3_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args3_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args3_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args4_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args4_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args4_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args5_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args5_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 args5_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch0_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch0_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch0_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch1_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch1_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch1_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch2_0 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch2_1 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
fn_801b49c8 dispatch2_2 FAIL fn_801B49C8 56/58 first@003c reloc=None/None
```

## text_iterator_step

The call-result aliases preserved cmpwi. Initializing start from the loaded value sometimes shortened the function by four bytes. Testing the equivalent unsigned bound > 1 lost another matching instruction.

### Representative source diff

```diff
--- production
+++ start1_call1
@@ -21,10 +21,10 @@
     short id = *(short*)(p26c + 4);
     void* c4 = *(void**)((char*)_g_Game + 0xC4);
     if (id == 0) return;
-    if (fn_80083148(c4, id) == 0) return;
+    c4 = fn_80083148(c4, id); if (!c4) return;
 
     unsigned short r0 = *(unsigned short*)(p26c + 6);
-    int start = (r0 == 0) ? 1 : r0;
+    int start = r0; if (!start) start = 1;
 
     int end;
     if (*(int*)(p + 0x274) == 0) {
```

Retail

```asm
00000038 <fn_801A0998+0x38>:
  38:	7f 84 e3 78 	mr      r4,r28
  3c:	48 00 00 01 	bl      3c <fn_801A0998+0x3c>
  40:	7c 63 1b 79 	mr.     r3,r3
  44:	41 82 00 d0 	beq     114 <fn_801A0998+0x114>
  48:	a0 1f 00 06 	lhz     r0,6(r31)
  4c:	2c 00 00 00 	cmpwi   r0,0
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

Production baseline

```asm
00000038 <fn_801A0998+0x38>:
  38:	7f 84 e3 78 	mr      r4,r28
  3c:	48 00 00 01 	bl      3c <fn_801A0998+0x3c>
  40:	2c 03 00 00 	cmpwi   r3,0
  44:	41 82 01 14 	beq     158 <fn_801A0998+0x158>
  48:	a0 1f 00 06 	lhz     r0,6(r31)
  4c:	3b e0 00 01 	li      r31,1
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

start1_call1

```asm
00000038 <fn_801A0998+0x38>:
  38:	7f 84 e3 78 	mr      r4,r28
  3c:	48 00 00 01 	bl      3c <fn_801A0998+0x3c>
  40:	2c 03 00 00 	cmpwi   r3,0
  44:	41 82 01 10 	beq     154 <fn_801A0998+0x154>
  48:	a3 ff 00 06 	lhz     r31,6(r31)
  4c:	2c 1f 00 00 	cmpwi   r31,0
    ... (3 more lines of retail disassembly omitted; regenerate locally with tools/diff/objdiff_uni.py)
```

### Strict verifier results

```text
text_iterator_step baseline FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start0_call0 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start0_call1 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start0_call2 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start1_call0 FAIL fn_801A0998 size 292/296
text_iterator_step start1_call1 FAIL fn_801A0998 size 292/296
text_iterator_step start1_call2 FAIL fn_801A0998 size 292/296
text_iterator_step start2_call0 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start2_call1 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start2_call2 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start3_call0 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start3_call1 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step start3_call2 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init0 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init1 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init2 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init3 FAIL fn_801A0998 70/74 first@0040 reloc=None/None
text_iterator_step init4 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init5 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init6 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init7 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init8 FAIL fn_801A0998 70/74 first@0040 reloc=None/None
text_iterator_step init9 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init10 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init11 FAIL fn_801A0998 size 292/296
text_iterator_step init12 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
text_iterator_step init13 FAIL fn_801A0998 70/74 first@0040 reloc=None/None
text_iterator_step init14 FAIL fn_801A0998 71/74 first@0040 reloc=None/None
```

## fn_8019a1c0

Reordering the offset, descriptor and null-test definitions retained the register mismatch. Using the vtable base directly with a 0x28c callback displacement shortened the function by four bytes.

### Representative source diff

```diff
--- production
+++ base2_0
@@ -24,8 +24,8 @@
             int a = 0;
             char* obj2 = *reinterpret_cast<char**>(p + 0x144);
             int thisOffset = *reinterpret_cast<short*>(vtable + 0x288);
-            char* descriptor = vtable + 0x288;
-            int isNull = obj2 == 0;
+            char* descriptor = vtable;
+            bool isNull = obj2 == 0;
             obj = obj2;
             void* adjThis = static_cast<char*>(player) + thisOffset;
             if (!isNull) {
@@ -39,7 +39,7 @@
             obj = reinterpret_cast<char*>(a);
 
             Callback callback =
-                *reinterpret_cast<Callback*>(descriptor + 4);
+                *reinterpret_cast<Callback*>(descriptor + 0x28c);
 
             int out1;
             float out2;
```

Retail

```asm
00000058 <fn_8019A1C0+0x58>:
  58:	81 5e 01 44 	lwz     r10,324(r30)
  5c:	a9 69 02 88 	lha     r11,648(r9)
  60:	39 09 02 88 	addi    r8,r9,648
  64:	20 ea 00 00 	subfic  r7,r10,0
  68:	7c 07 51 14 	adde    r0,r7,r10
  6c:	7d 49 53 78 	mr      r9,r10
  70:	7c 7f 5a 14 	add     r3,r31,r11
  74:	2c 00 00 00 	cmpwi   r0,0
```

Production baseline

```asm
00000058 <fn_8019A1C0+0x58>:
  58:	81 5e 01 44 	lwz     r10,324(r30)
  5c:	a8 09 02 88 	lha     r0,648(r9)
  60:	39 09 02 88 	addi    r8,r9,648
  64:	21 2a 00 00 	subfic  r9,r10,0
  68:	7d 69 51 14 	adde    r11,r9,r10
  6c:	7d 49 53 78 	mr      r9,r10
  70:	7c 7f 02 14 	add     r3,r31,r0
  74:	2c 0b 00 00 	cmpwi   r11,0
```

base2_0

```asm
00000058 <fn_8019A1C0+0x58>:
  58:	81 5e 01 44 	lwz     r10,324(r30)
  5c:	a8 08 02 88 	lha     r0,648(r8)
  60:	21 6a 00 00 	subfic  r11,r10,0
  64:	7d 2b 51 14 	adde    r9,r11,r10
  68:	7d 4b 53 78 	mr      r11,r10
  6c:	7c 7f 02 14 	add     r3,r31,r0
  70:	2c 09 00 00 	cmpwi   r9,0
  74:	40 82 00 7c 	bne     f0 <fn_8019A1C0+0xf0>
			74: R_PPC_REL14	.text+0x7c
```

### Strict verifier results

```text
fn_8019a1c0 baseline FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order0_0 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order0_1 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order1_0 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order1_1 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order2_0 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order2_1 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order3_0 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order3_1 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order4_0 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order4_1 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order5_0 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 order5_1 FAIL fn_8019A1C0 51/56 first@005c reloc=None/None
fn_8019a1c0 base0_0 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base0_1 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base0_2 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base1_0 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base1_1 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base1_2 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base2_0 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base2_1 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base2_2 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base3_0 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base3_1 FAIL fn_8019A1C0 size 220/224
fn_8019a1c0 base3_2 FAIL fn_8019A1C0 size 220/224
```
