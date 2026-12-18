# fn_8019ec60 focused promotion work — 2026-11-18

## Current status

Native C++ allocation now passes strict verification at 36/36. configure.py marks the unit Matching and build.ninja confirms linked True. The linked DOL SHA-1 matches retail. All four promotion gates passed. The regenerated dashboard lists Matching with 144/144 bytes, and promotion-list.md records OK fn_8019EC60 36/36. The diagnostic volatile-store variants were discarded. Both register pins were removed during the prior seven-unit sweep.

## Baseline source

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

## Scheduler finding

Both sched1 and sched2 select the owner store before the r4 argument copy. In sched2, the owner store and r4 copy occupy cycle 10, followed by the vtable store at cycle 11. Retail instead emits mr r4,r30, then the vtable store, then the owner store. The strict verifier compares this order.

## Candidate results

### aggregate

```text
aggregate0 FAIL fn_8019EC60 size 224/144
aggregate1 FAIL fn_8019EC60 size 220/144
aggregate2 FAIL fn_8019EC60 size 224/144
aggregate3 FAIL fn_8019EC60 size 196/144
aggregate4 FAIL fn_8019EC60 size 196/144
aggregate5 FAIL fn_8019EC60 size 196/144
aggregate6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
aggregate7 FAIL fn_8019EC60 27/36 first@0010 reloc=None/None
aggregate8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### alias

```text
alias0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
alias15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### bases

```text
base0 FAIL fn_8019EC60 size 148/144
base1 FAIL fn_8019EC60 size 148/144
base2 FAIL fn_8019EC60 size 148/144
base3 FAIL fn_8019EC60 size 148/144
base4 FAIL fn_8019EC60 size 148/144
base5 FAIL fn_8019EC60 size 148/144
base6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
base7 FAIL fn_8019EC60 size 148/144
base8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
base9 FAIL fn_8019EC60 size 148/144
base10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
base11 FAIL fn_8019EC60 size 148/144
base12 FAIL fn_8019EC60 size 148/144
base13 FAIL fn_8019EC60 size 148/144
base14 FAIL fn_8019EC60 size 148/144
base15 FAIL fn_8019EC60 size 148/144
base16 FAIL fn_8019EC60 size 148/144
base17 FAIL fn_8019EC60 size 148/144
base18 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
base19 FAIL fn_8019EC60 size 148/144
base20 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
base21 FAIL fn_8019EC60 size 148/144
base22 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
base23 FAIL fn_8019EC60 size 148/144
base24 FAIL fn_8019EC60 size 148/144
base25 FAIL fn_8019EC60 size 148/144
base26 FAIL fn_8019EC60 size 148/144
base27 FAIL fn_8019EC60 size 148/144
base28 FAIL fn_8019EC60 size 148/144
base29 FAIL fn_8019EC60 size 148/144
```

### bitfields

```text
bitfields0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields2 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
bitfields3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields6 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
bitfields7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### callcopy

```text
callcopy0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy12 FAIL fn_8019EC60 size 140/144
callcopy13 FAIL fn_8019EC60 size 140/144
callcopy14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy24 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy25 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy26 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy27 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy28 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy29 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### callee

```text
callee0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee3 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
callee4 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
callee5 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
callee6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callee11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### cleanup

```text
cleanup0 FAIL fn_8019EC60 size 172/144
cleanup1 FAIL fn_8019EC60 size 172/144
cleanup2 FAIL fn_8019EC60 size 172/144
cleanup3 FAIL fn_8019EC60 size 172/144
cleanup4 FAIL fn_8019EC60 size 172/144
cleanup5 FAIL fn_8019EC60 size 172/144
cleanup6 FAIL fn_8019EC60 size 172/144
cleanup7 FAIL fn_8019EC60 size 172/144
cleanup8 FAIL fn_8019EC60 size 172/144
cleanup9 FAIL fn_8019EC60 size 172/144
cleanup10 FAIL fn_8019EC60 size 172/144
cleanup11 FAIL fn_8019EC60 size 172/144
```

### combine

```text
combine0 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine1 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine2 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine3 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine4 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine5 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine6 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine7 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine8 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine9 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine10 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine11 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine12 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine13 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine14 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine15 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine16 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine17 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine18 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine19 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine20 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine21 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine22 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine23 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine24 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine25 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine26 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine27 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine28 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine29 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine30 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine31 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine32 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine33 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine34 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine35 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine36 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine37 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine38 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine39 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine40 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine41 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine42 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine43 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine44 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine45 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine46 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine47 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine48 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine49 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine50 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine51 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine52 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine53 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine54 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine55 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine56 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine57 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine58 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine59 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine60 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine61 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine62 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine63 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine64 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine65 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine66 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine67 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine68 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine69 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine70 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine71 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine72 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine73 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine74 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine75 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine76 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine77 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine78 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine79 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
combine80 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
```

### copy

```text
copy0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copy11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### copyreturn

```text
copyreturn0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### ctors

```text
ctor0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
ctor7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### diamonds

```text
diamond0 FAIL fn_8019EC60 size 148/144
diamond1 FAIL fn_8019EC60 size 148/144
diamond2 FAIL fn_8019EC60 size 184/144
diamond3 FAIL fn_8019EC60 size 184/144
diamond4 FAIL fn_8019EC60 size 148/144
diamond5 FAIL fn_8019EC60 size 172/144
diamond6 FAIL fn_8019EC60 size 148/144
diamond7 FAIL fn_8019EC60 size 148/144
diamond8 FAIL fn_8019EC60 size 184/144
diamond9 FAIL fn_8019EC60 size 184/144
diamond10 FAIL fn_8019EC60 size 148/144
diamond11 FAIL fn_8019EC60 size 172/144
diamond12 FAIL fn_8019EC60 size 148/144
diamond13 FAIL fn_8019EC60 size 148/144
diamond14 FAIL fn_8019EC60 size 188/144
diamond15 FAIL fn_8019EC60 size 188/144
diamond16 FAIL fn_8019EC60 size 148/144
diamond17 FAIL fn_8019EC60 size 172/144
```

### flag

```text
flag0 FAIL fn_8019EC60 size 136/144
flag1 FAIL fn_8019EC60 size 136/144
flag2 Z:/tmp/ecfocus/flag2.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag2.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag2.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
flag3 Z:/tmp/ecfocus/flag3.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag3.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag3.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
flag4 FAIL fn_8019EC60 size 136/144
flag5 FAIL fn_8019EC60 size 136/144
flag6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
flag7 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
flag8 FAIL fn_8019EC60 size 136/144
flag9 FAIL fn_8019EC60 size 136/144
flag10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
flag11 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
flag12 FAIL fn_8019EC60 size 136/144
flag13 FAIL fn_8019EC60 size 136/144
flag14 Z:/tmp/ecfocus/flag14.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag14.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag14.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
flag15 Z:/tmp/ecfocus/flag15.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag15.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag15.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
```

### helpers

```text
typed0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
typed17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
slot0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
slot1 Z:/tmp/ecfocus/slot1.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/slot1.cpp:18: parse error before `('
slot2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
slot3 Z:/tmp/ecfocus/slot3.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/slot3.cpp:18: parse error before `('
```

### hoist

```text
hoist0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
hoist1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
hoist2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
hoist3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### member

```text
member0 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
member1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
member2 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
member3 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
member4 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
member5 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
member6 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
member7 FAIL fn_8019EC60 32/36 first@0044 reloc=None/None
```

### order

```text
order0_0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
order0_1 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
order1_0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
order1_1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
order2_0 FAIL fn_8019EC60 29/36 first@002c reloc=None/None
order2_1 FAIL fn_8019EC60 29/36 first@002c reloc=None/None
order3_0 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order3_1 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order4_0 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order4_1 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order5_0 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order5_1 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order6_0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
order6_1 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
order7_0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
order7_1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
order8_0 FAIL fn_8019EC60 31/36 first@0034 reloc=None/None
order8_1 FAIL fn_8019EC60 31/36 first@0034 reloc=None/None
order9_0 FAIL fn_8019EC60 27/36 first@0010 reloc=None/None
order9_1 FAIL fn_8019EC60 27/36 first@0010 reloc=None/None
order10_0 FAIL fn_8019EC60 30/36 first@0034 reloc=None/None
order10_1 FAIL fn_8019EC60 30/36 first@0034 reloc=None/None
order11_0 FAIL fn_8019EC60 27/36 first@0010 reloc=None/None
order11_1 FAIL fn_8019EC60 28/36 first@0010 reloc=None/None
order12_0 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order12_1 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order13_0 FAIL fn_8019EC60 27/36 first@002c reloc=None/None
order13_1 FAIL fn_8019EC60 27/36 first@002c reloc=None/None
order14_0 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order14_1 FAIL fn_8019EC60 28/36 first@002c reloc=None/None
order15_0 FAIL fn_8019EC60 24/36 first@0010 reloc=None/None
order15_1 FAIL fn_8019EC60 24/36 first@0010 reloc=None/None
order16_0 FAIL fn_8019EC60 29/36 first@002c reloc=None/None
order16_1 FAIL fn_8019EC60 24/36 first@0010 reloc=None/None
order17_0 FAIL fn_8019EC60 26/36 first@0010 reloc=None/None
order17_1 FAIL fn_8019EC60 24/36 first@0010 reloc=None/None
order18_0 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order18_1 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order19_0 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order19_1 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order20_0 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order20_1 FAIL fn_8019EC60 30/36 first@002c reloc=None/None
order21_0 FAIL fn_8019EC60 29/36 first@0010 reloc=None/None
order21_1 FAIL fn_8019EC60 29/36 first@0010 reloc=None/None
order22_0 FAIL fn_8019EC60 29/36 first@002c reloc=None/None
order22_1 FAIL fn_8019EC60 29/36 first@002c reloc=None/None
order23_0 FAIL fn_8019EC60 26/36 first@0010 reloc=None/None
order23_1 FAIL fn_8019EC60 26/36 first@0010 reloc=None/None
```

### qualifiers

```text
qual0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual18 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual19 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual20 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual21 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual22 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual23 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual24 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual25 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual26 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual27 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual28 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual29 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual30 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual31 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual32 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual33 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual34 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual35 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual36 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual37 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual38 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual39 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual40 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual41 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual42 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual43 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual44 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual45 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual46 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual47 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual48 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual49 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual50 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual51 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual52 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual53 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual54 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual55 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual56 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual57 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual58 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual59 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual60 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual61 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual62 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual63 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual64 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual65 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual66 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual67 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual68 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual69 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual70 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual71 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual72 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual73 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual74 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual75 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual76 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual77 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual78 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual79 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual80 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### return64

```text
r64_0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
r64_15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### shape

```text
shape0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape18 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape19 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape20 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape21 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape22 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape23 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape24 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape25 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape26 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape27 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape28 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape29 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape30 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape31 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape32 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape33 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape34 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
shape35 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### splitargs

```text
split0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split3 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
split4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split5 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
split6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split11 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
split12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
split17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### symbol

```text
symbol0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol1 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol3 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol5 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol7 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol9 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol11 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol13 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
symbol14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
symbol15 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
```

### vol

```text
volatile0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
volatile1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
volatile2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
volatile3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
volatile4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
volatile5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
volatile6 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
volatile7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

### wrap

```text
wrap0 FAIL fn_8019EC60 size 152/144
wrap1 FAIL fn_8019EC60 size 152/144
wrap2 FAIL fn_8019EC60 size 152/144
wrap3 FAIL fn_8019EC60 size 152/144
wrap4 FAIL fn_8019EC60 size 148/144
wrap5 FAIL fn_8019EC60 size 148/144
wrap6 FAIL fn_8019EC60 size 148/144
wrap7 FAIL fn_8019EC60 size 148/144
```

## volatile6

### Source diff

```diff
--- production
+++ volatile6
@@ -14,7 +14,8 @@
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    *(void* volatile*)(actor + 0x260) = &lbl_802B6CC0; *(void* volatile*)(actor + 0x268) = arg;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

### Full assembly diff

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019ec60.cpp"							      |	.file "volatile6.cpp"

# 0x00000000..0x00000090 | size: 0x90						# 0x00000000..0x00000090 | size: 0x90
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x90							# .text:0x0 | size: 0x90
.fn fn_8019EC60, global								.fn fn_8019EC60, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 00000154  94 21 FF E0 */	stwu r1, -0x20(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000158  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 0000015C  BF 81 00 10 */	stmw r28, 0x10(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 00000160  90 01 00 24 */	stw r0, 0x24(r1)
/* 00000010 00000050  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000010 00000164  7C 7D 1B 78 */	mr r29, r3
/* 00000014 00000054  7C 9C 23 78 */	mr r28, r4			      |	/* 00000014 00000168  7C 9C 23 78 */	mr r28, r4
/* 00000018 00000058  38 60 02 F0 */	li r3, 0x2f0			      |	/* 00000018 0000016C  38 60 02 F0 */	li r3, 0x2f0
/* 0000001C 0000005C  48 00 00 01 */	bl __nw__FUi			      |	/* 0000001C 00000170  48 00 00 01 */	bl __nw__FUi
/* 00000020 00000060  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000020 00000174  7C 7E 1B 78 */	mr r30, r3
/* 00000024 00000064  38 80 00 01 */	li r4, 0x1			      |	/* 00000024 00000178  38 80 00 01 */	li r4, 0x1
/* 00000028 00000068  48 00 00 01 */	bl fn_801F06D0			      |	/* 00000028 0000017C  48 00 00 01 */	bl fn_801F06D0
/* 0000002C 0000006C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)		      |	/* 0000002C 00000180  88 1E 02 E9 */	lbz r0, 0x2e9(r30)
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha		      |	/* 00000030 00000184  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha
/* 00000034 00000074  80 7D 00 58 */	lwz r3, 0x58(r29)		      |	/* 00000034 00000188  80 7D 00 58 */	lwz r3, 0x58(r29)
/* 00000038 00000078  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l	      |	/* 00000038 0000018C  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l
/* 0000003C 0000007C  98 01 00 08 */	stb r0, 0x8(r1)			      |	/* 0000003C 00000190  98 01 00 08 */	stb r0, 0x8(r1)
/* 00000040 00000080  38 A0 00 00 */	li r5, 0x0			      |	/* 00000040 00000194  38 A0 00 00 */	li r5, 0x0
/* 00000044 00000084  7F C4 F3 78 */	mr r4, r30			      |	/* 00000044 00000198  91 3E 02 60 */	stw r9, 0x260(r30)
/* 00000048 00000088  91 3E 02 60 */	stw r9, 0x260(r30)		      |	/* 00000048 0000019C  7F C4 F3 78 */	mr r4, r30
/* 0000004C 0000008C  93 9E 02 68 */	stw r28, 0x268(r30)		      |	/* 0000004C 000001A0  93 9E 02 68 */	stw r28, 0x268(r30)
/* 00000050 00000090  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct |	/* 00000050 000001A4  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct
/* 00000054 00000094  81 3E 02 60 */	lwz r9, 0x260(r30)		      |	/* 00000054 000001A8  81 3E 02 60 */	lwz r9, 0x260(r30)
/* 00000058 00000098  A8 69 03 18 */	lha r3, 0x318(r9)		      |	/* 00000058 000001AC  A8 69 03 18 */	lha r3, 0x318(r9)
/* 0000005C 0000009C  80 09 03 1C */	lwz r0, 0x31c(r9)		      |	/* 0000005C 000001B0  80 09 03 1C */	lwz r0, 0x31c(r9)
/* 00000060 000000A0  7C 7E 1A 14 */	add r3, r30, r3			      |	/* 00000060 000001B4  7C 7E 1A 14 */	add r3, r30, r3
/* 00000064 000000A4  7C 08 03 A6 */	mtlr r0				      |	/* 00000064 000001B8  7C 08 03 A6 */	mtlr r0
/* 00000068 000000A8  4E 80 00 21 */	blrl				      |	/* 00000068 000001BC  4E 80 00 21 */	blrl
/* 0000006C 000000AC  7F 83 E3 78 */	mr r3, r28			      |	/* 0000006C 000001C0  7F 83 E3 78 */	mr r3, r28
/* 00000070 000000B0  7F C4 F3 78 */	mr r4, r30			      |	/* 00000070 000001C4  7F C4 F3 78 */	mr r4, r30
/* 00000074 000000B4  48 00 00 01 */	bl fn_801936B4			      |	/* 00000074 000001C8  48 00 00 01 */	bl fn_801936B4
/* 00000078 000000B8  7F C3 F3 78 */	mr r3, r30			      |	/* 00000078 000001CC  7F C3 F3 78 */	mr r3, r30
/* 0000007C 000000BC  80 01 00 24 */	lwz r0, 0x24(r1)		      |	/* 0000007C 000001D0  80 01 00 24 */	lwz r0, 0x24(r1)
/* 00000080 000000C0  7C 08 03 A6 */	mtlr r0				      |	/* 00000080 000001D4  7C 08 03 A6 */	mtlr r0
/* 00000084 000000C4  BB 81 00 10 */	lmw r28, 0x10(r1)		      |	/* 00000084 000001D8  BB 81 00 10 */	lmw r28, 0x10(r1)
/* 00000088 000000C8  38 21 00 20 */	addi r1, r1, 0x20		      |	/* 00000088 000001DC  38 21 00 20 */	addi r1, r1, 0x20
/* 0000008C 000000CC  4E 80 00 20 */	blr				      |	/* 0000008C 000001E0  4E 80 00 20 */	blr
.endfn fn_8019EC60								.endfn fn_8019EC60
```

## copy0

### Source diff

```diff
--- production
+++ copy0
@@ -1,3 +1,4 @@
+struct Word { void* p; };
 
 extern "C" {
 extern void* lbl_802B6CC0;
@@ -14,7 +15,9 @@
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    Word vt = { &lbl_802B6CC0 }; Word owner = { a };
+    *(Word*)(actor + 0x260) = vt; *(Word*)(actor + 0x268) = owner;
+    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

### Full assembly diff

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019ec60.cpp"							      |	.file "copy0.cpp"

# 0x00000000..0x00000090 | size: 0x90						# 0x00000000..0x00000090 | size: 0x90
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x90							# .text:0x0 | size: 0x90
.fn fn_8019EC60, global								.fn fn_8019EC60, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 00000150  94 21 FF E0 */	stwu r1, -0x20(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000154  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 00000158  BF 81 00 10 */	stmw r28, 0x10(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 0000015C  90 01 00 24 */	stw r0, 0x24(r1)
/* 00000010 00000050  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000010 00000160  7C 7D 1B 78 */	mr r29, r3
/* 00000014 00000054  7C 9C 23 78 */	mr r28, r4			      |	/* 00000014 00000164  7C 9C 23 78 */	mr r28, r4
/* 00000018 00000058  38 60 02 F0 */	li r3, 0x2f0			      |	/* 00000018 00000168  38 60 02 F0 */	li r3, 0x2f0
/* 0000001C 0000005C  48 00 00 01 */	bl __nw__FUi			      |	/* 0000001C 0000016C  48 00 00 01 */	bl __nw__FUi
/* 00000020 00000060  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000020 00000170  7C 7E 1B 78 */	mr r30, r3
/* 00000024 00000064  38 80 00 01 */	li r4, 0x1			      |	/* 00000024 00000174  38 80 00 01 */	li r4, 0x1
/* 00000028 00000068  48 00 00 01 */	bl fn_801F06D0			      |	/* 00000028 00000178  48 00 00 01 */	bl fn_801F06D0
/* 0000002C 0000006C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)		      |	/* 0000002C 0000017C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha		      |	/* 00000030 00000180  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha
/* 00000034 00000074  80 7D 00 58 */	lwz r3, 0x58(r29)		      |	/* 00000034 00000184  80 7D 00 58 */	lwz r3, 0x58(r29)
/* 00000038 00000078  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l	      |	/* 00000038 00000188  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l
/* 0000003C 0000007C  98 01 00 08 */	stb r0, 0x8(r1)			      |	/* 0000003C 0000018C  98 01 00 08 */	stb r0, 0x8(r1)
/* 00000040 00000080  38 A0 00 00 */	li r5, 0x0			      |	/* 00000040 00000190  38 A0 00 00 */	li r5, 0x0
/* 00000044 00000084  7F C4 F3 78 */	mr r4, r30			      |	/* 00000044 00000194  93 9E 02 68 */	stw r28, 0x268(r30)
/* 00000048 00000088  91 3E 02 60 */	stw r9, 0x260(r30)		      |	/* 00000048 00000198  7F C4 F3 78 */	mr r4, r30
/* 0000004C 0000008C  93 9E 02 68 */	stw r28, 0x268(r30)		      |	/* 0000004C 0000019C  91 3E 02 60 */	stw r9, 0x260(r30)
/* 00000050 00000090  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct |	/* 00000050 000001A0  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct
/* 00000054 00000094  81 3E 02 60 */	lwz r9, 0x260(r30)		      |	/* 00000054 000001A4  81 3E 02 60 */	lwz r9, 0x260(r30)
/* 00000058 00000098  A8 69 03 18 */	lha r3, 0x318(r9)		      |	/* 00000058 000001A8  A8 69 03 18 */	lha r3, 0x318(r9)
/* 0000005C 0000009C  80 09 03 1C */	lwz r0, 0x31c(r9)		      |	/* 0000005C 000001AC  80 09 03 1C */	lwz r0, 0x31c(r9)
/* 00000060 000000A0  7C 7E 1A 14 */	add r3, r30, r3			      |	/* 00000060 000001B0  7C 7E 1A 14 */	add r3, r30, r3
/* 00000064 000000A4  7C 08 03 A6 */	mtlr r0				      |	/* 00000064 000001B4  7C 08 03 A6 */	mtlr r0
/* 00000068 000000A8  4E 80 00 21 */	blrl				      |	/* 00000068 000001B8  4E 80 00 21 */	blrl
/* 0000006C 000000AC  7F 83 E3 78 */	mr r3, r28			      |	/* 0000006C 000001BC  7F 83 E3 78 */	mr r3, r28
/* 00000070 000000B0  7F C4 F3 78 */	mr r4, r30			      |	/* 00000070 000001C0  7F C4 F3 78 */	mr r4, r30
/* 00000074 000000B4  48 00 00 01 */	bl fn_801936B4			      |	/* 00000074 000001C4  48 00 00 01 */	bl fn_801936B4
/* 00000078 000000B8  7F C3 F3 78 */	mr r3, r30			      |	/* 00000078 000001C8  7F C3 F3 78 */	mr r3, r30
/* 0000007C 000000BC  80 01 00 24 */	lwz r0, 0x24(r1)		      |	/* 0000007C 000001CC  80 01 00 24 */	lwz r0, 0x24(r1)
/* 00000080 000000C0  7C 08 03 A6 */	mtlr r0				      |	/* 00000080 000001D0  7C 08 03 A6 */	mtlr r0
/* 00000084 000000C4  BB 81 00 10 */	lmw r28, 0x10(r1)		      |	/* 00000084 000001D4  BB 81 00 10 */	lmw r28, 0x10(r1)
/* 00000088 000000C8  38 21 00 20 */	addi r1, r1, 0x20		      |	/* 00000088 000001D8  38 21 00 20 */	addi r1, r1, 0x20
/* 0000008C 000000CC  4E 80 00 20 */	blr				      |	/* 0000008C 000001DC  4E 80 00 20 */	blr
.endfn fn_8019EC60								.endfn fn_8019EC60
```

## cleanup0

### Source diff

```diff
--- production
+++ cleanup0
@@ -5,6 +5,9 @@
 void fn_801F06D0(void*, int);
 void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
 void fn_801936B4(void*, void*);
+
+struct Writer { char* p; void* a; ~Writer() { *(void**)(p + 0x260) = &lbl_802B6CC0; *(void**)(p + 0x268) = a; } };
+static inline char* initialize(char* p, void* a) { Writer w = {p,a}; return p; }
 
 void* fn_8019EC60(char* self, void* arg) {
     char* s = self;
@@ -14,7 +17,7 @@
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
     
-    SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
+    SpawnActor__6CLevelFP6CActorP6CActor(level, initialize(actor, a), 0);
 
     char* vtable = *(char**)(actor + 0x260);
     short offset = *(short*)(vtable + 0x318);
```

### Full assembly diff

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019ec60.cpp"							      |	.file "cleanup0.cpp"

# 0x00000000..0x00000090 | size: 0x90					      |	# 0x00000000..0x000000AC | size: 0xAC
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x90						      |	# .text:0x0 | size: 0xAC
.fn fn_8019EC60, global								.fn fn_8019EC60, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 00000154  94 21 FF D8 */	stwu r1, -0x28(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000158  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 0000015C  BF 81 00 18 */	stmw r28, 0x18(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 00000160  90 01 00 2C */	stw r0, 0x2c(r1)
/* 00000010 00000050  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000010 00000164  7C 7D 1B 78 */	mr r29, r3
/* 00000014 00000054  7C 9C 23 78 */	mr r28, r4			      |	/* 00000014 00000168  7C 9C 23 78 */	mr r28, r4
/* 00000018 00000058  38 60 02 F0 */	li r3, 0x2f0			      |	/* 00000018 0000016C  38 60 02 F0 */	li r3, 0x2f0
/* 0000001C 0000005C  48 00 00 01 */	bl __nw__FUi			      |	/* 0000001C 00000170  48 00 00 01 */	bl __nw__FUi
/* 00000020 00000060  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000020 00000174  7C 7E 1B 78 */	mr r30, r3
/* 00000024 00000064  38 80 00 01 */	li r4, 0x1			      |	/* 00000024 00000178  38 80 00 01 */	li r4, 0x1
/* 00000028 00000068  48 00 00 01 */	bl fn_801F06D0			      |	/* 00000028 0000017C  48 00 00 01 */	bl fn_801F06D0
/* 0000002C 0000006C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)		      |	/* 0000002C 00000180  7F C9 F3 78 */	mr r9, r30
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha		      |	/* 00000030 00000184  88 1E 02 E9 */	lbz r0, 0x2e9(r30)
/* 00000034 00000074  80 7D 00 58 */	lwz r3, 0x58(r29)		      |	/* 00000034 00000188  7F 8A E3 78 */	mr r10, r28
/* 00000038 00000078  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l	      |	/* 00000038 0000018C  3D 60 00 00 */	lis r11, lbl_802B6CC0@ha
/* 0000003C 0000007C  98 01 00 08 */	stb r0, 0x8(r1)			      |	/* 0000003C 00000190  91 21 00 10 */	stw r9, 0x10(r1)
/* 00000040 00000080  38 A0 00 00 */	li r5, 0x0			      |	/* 00000040 00000194  91 41 00 14 */	stw r10, 0x14(r1)
/* 00000044 00000084  7F C4 F3 78 */	mr r4, r30			      |	/* 00000044 00000198  39 6B 00 00 */	addi r11, r11, lbl_802B6CC0@l
/* 00000048 00000088  91 3E 02 60 */	stw r9, 0x260(r30)		      |	/* 00000048 0000019C  38 A0 00 00 */	li r5, 0x0
/* 0000004C 0000008C  93 9E 02 68 */	stw r28, 0x268(r30)		      |	/* 0000004C 000001A0  7F C4 F3 78 */	mr r4, r30
/* 00000050 00000090  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct |	/* 00000050 000001A4  80 7D 00 58 */	lwz r3, 0x58(r29)
/* 00000054 00000094  81 3E 02 60 */	lwz r9, 0x260(r30)		      |	/* 00000054 000001A8  81 41 00 10 */	lwz r10, 0x10(r1)
/* 00000058 00000098  A8 69 03 18 */	lha r3, 0x318(r9)		      |	/* 00000058 000001AC  98 01 00 08 */	stb r0, 0x8(r1)
/* 0000005C 0000009C  80 09 03 1C */	lwz r0, 0x31c(r9)		      |	/* 0000005C 000001B0  91 6A 02 60 */	stw r11, 0x260(r10)
/* 00000060 000000A0  7C 7E 1A 14 */	add r3, r30, r3			      |	/* 00000060 000001B4  81 21 00 10 */	lwz r9, 0x10(r1)
/* 00000064 000000A4  7C 08 03 A6 */	mtlr r0				      |	/* 00000064 000001B8  80 01 00 14 */	lwz r0, 0x14(r1)
/* 00000068 000000A8  4E 80 00 21 */	blrl				      |	/* 00000068 000001BC  90 09 02 68 */	stw r0, 0x268(r9)
/* 0000006C 000000AC  7F 83 E3 78 */	mr r3, r28			      |	/* 0000006C 000001C0  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct
/* 00000070 000000B0  7F C4 F3 78 */	mr r4, r30			      |	/* 00000070 000001C4  81 3E 02 60 */	lwz r9, 0x260(r30)
/* 00000074 000000B4  48 00 00 01 */	bl fn_801936B4			      |	/* 00000074 000001C8  A8 69 03 18 */	lha r3, 0x318(r9)
/* 00000078 000000B8  7F C3 F3 78 */	mr r3, r30			      |	/* 00000078 000001CC  80 09 03 1C */	lwz r0, 0x31c(r9)
/* 0000007C 000000BC  80 01 00 24 */	lwz r0, 0x24(r1)		      |	/* 0000007C 000001D0  7C 7E 1A 14 */	add r3, r30, r3
/* 00000080 000000C0  7C 08 03 A6 */	mtlr r0				      |	/* 00000080 000001D4  7C 08 03 A6 */	mtlr r0
/* 00000084 000000C4  BB 81 00 10 */	lmw r28, 0x10(r1)		      |	/* 00000084 000001D8  4E 80 00 21 */	blrl
/* 00000088 000000C8  38 21 00 20 */	addi r1, r1, 0x20		      |	/* 00000088 000001DC  7F 83 E3 78 */	mr r3, r28
/* 0000008C 000000CC  4E 80 00 20 */	blr				      |	/* 0000008C 000001E0  7F C4 F3 78 */	mr r4, r30
									      >	/* 00000090 000001E4  48 00 00 01 */	bl fn_801936B4
									      >	/* 00000094 000001E8  7F C3 F3 78 */	mr r3, r30
									      >	/* 00000098 000001EC  80 01 00 2C */	lwz r0, 0x2c(r1)
									      >	/* 0000009C 000001F0  7C 08 03 A6 */	mtlr r0
									      >	/* 000000A0 000001F4  BB 81 00 18 */	lmw r28, 0x18(r1)
									      >	/* 000000A4 000001F8  38 21 00 28 */	addi r1, r1, 0x28
									      >	/* 000000A8 000001FC  4E 80 00 20 */	blr
.endfn fn_8019EC60								.endfn fn_8019EC60
```

## flag0

### Source diff

```diff
--- production
+++ flag0
@@ -1,3 +1,4 @@
+struct Flag { char value; };
 
 extern "C" {
 extern void* lbl_802B6CC0;
@@ -12,7 +13,7 @@
     char* actor = (char*)__nw__FUi(0x2F0);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
-    volatile char dummy = actor[0x2E9];
+    Flag dummy = *(Flag*)(actor + 0x2E9);
     
     SpawnActor__6CLevelFP6CActorP6CActor(level, actor, (*(void**)(actor + 0x268) = a, *(void**)(actor + 0x260) = &lbl_802B6CC0, (void*)0));
 
```

### Full assembly diff

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019ec60.cpp"							      |	.file "flag0.cpp"

# 0x00000000..0x00000090 | size: 0x90					      |	# 0x00000000..0x00000088 | size: 0x88
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x90						      |	# .text:0x0 | size: 0x88
.fn fn_8019EC60, global								.fn fn_8019EC60, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 00000150  94 21 FF E8 */	stwu r1, -0x18(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000154  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 00000158  BF 81 00 08 */	stmw r28, 0x8(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 0000015C  90 01 00 1C */	stw r0, 0x1c(r1)
/* 00000010 00000050  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000010 00000160  7C 7D 1B 78 */	mr r29, r3
/* 00000014 00000054  7C 9C 23 78 */	mr r28, r4			      |	/* 00000014 00000164  7C 9C 23 78 */	mr r28, r4
/* 00000018 00000058  38 60 02 F0 */	li r3, 0x2f0			      |	/* 00000018 00000168  38 60 02 F0 */	li r3, 0x2f0
/* 0000001C 0000005C  48 00 00 01 */	bl __nw__FUi			      |	/* 0000001C 0000016C  48 00 00 01 */	bl __nw__FUi
/* 00000020 00000060  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000020 00000170  7C 7E 1B 78 */	mr r30, r3
/* 00000024 00000064  38 80 00 01 */	li r4, 0x1			      |	/* 00000024 00000174  38 80 00 01 */	li r4, 0x1
/* 00000028 00000068  48 00 00 01 */	bl fn_801F06D0			      |	/* 00000028 00000178  48 00 00 01 */	bl fn_801F06D0
/* 0000002C 0000006C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)		      |	/* 0000002C 0000017C  80 7D 00 58 */	lwz r3, 0x58(r29)
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha		      |	/* 00000030 00000180  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha
/* 00000034 00000074  80 7D 00 58 */	lwz r3, 0x58(r29)		      |	/* 00000034 00000184  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l
/* 00000038 00000078  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l	      |	/* 00000038 00000188  93 9E 02 68 */	stw r28, 0x268(r30)
/* 0000003C 0000007C  98 01 00 08 */	stb r0, 0x8(r1)			      |	/* 0000003C 0000018C  38 A0 00 00 */	li r5, 0x0
/* 00000040 00000080  38 A0 00 00 */	li r5, 0x0			      |	/* 00000040 00000190  7F C4 F3 78 */	mr r4, r30
/* 00000044 00000084  7F C4 F3 78 */	mr r4, r30			      |	/* 00000044 00000194  91 3E 02 60 */	stw r9, 0x260(r30)
/* 00000048 00000088  91 3E 02 60 */	stw r9, 0x260(r30)		      |	/* 00000048 00000198  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct
/* 0000004C 0000008C  93 9E 02 68 */	stw r28, 0x268(r30)		      |	/* 0000004C 0000019C  81 3E 02 60 */	lwz r9, 0x260(r30)
/* 00000050 00000090  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct |	/* 00000050 000001A0  A8 69 03 18 */	lha r3, 0x318(r9)
/* 00000054 00000094  81 3E 02 60 */	lwz r9, 0x260(r30)		      |	/* 00000054 000001A4  80 09 03 1C */	lwz r0, 0x31c(r9)
/* 00000058 00000098  A8 69 03 18 */	lha r3, 0x318(r9)		      |	/* 00000058 000001A8  7C 7E 1A 14 */	add r3, r30, r3
/* 0000005C 0000009C  80 09 03 1C */	lwz r0, 0x31c(r9)		      |	/* 0000005C 000001AC  7C 08 03 A6 */	mtlr r0
/* 00000060 000000A0  7C 7E 1A 14 */	add r3, r30, r3			      |	/* 00000060 000001B0  4E 80 00 21 */	blrl
/* 00000064 000000A4  7C 08 03 A6 */	mtlr r0				      |	/* 00000064 000001B4  7F 83 E3 78 */	mr r3, r28
/* 00000068 000000A8  4E 80 00 21 */	blrl				      |	/* 00000068 000001B8  7F C4 F3 78 */	mr r4, r30
/* 0000006C 000000AC  7F 83 E3 78 */	mr r3, r28			      |	/* 0000006C 000001BC  48 00 00 01 */	bl fn_801936B4
/* 00000070 000000B0  7F C4 F3 78 */	mr r4, r30			      |	/* 00000070 000001C0  7F C3 F3 78 */	mr r3, r30
/* 00000074 000000B4  48 00 00 01 */	bl fn_801936B4			      |	/* 00000074 000001C4  80 01 00 1C */	lwz r0, 0x1c(r1)
/* 00000078 000000B8  7F C3 F3 78 */	mr r3, r30			      |	/* 00000078 000001C8  7C 08 03 A6 */	mtlr r0
/* 0000007C 000000BC  80 01 00 24 */	lwz r0, 0x24(r1)		      |	/* 0000007C 000001CC  BB 81 00 08 */	lmw r28, 0x8(r1)
/* 00000080 000000C0  7C 08 03 A6 */	mtlr r0				      |	/* 00000080 000001D0  38 21 00 18 */	addi r1, r1, 0x18
/* 00000084 000000C4  BB 81 00 10 */	lmw r28, 0x10(r1)		      |	/* 00000084 000001D4  4E 80 00 20 */	blr
/* 00000088 000000C8  38 21 00 20 */	addi r1, r1, 0x20		      <
/* 0000008C 000000CC  4E 80 00 20 */	blr				      <
.endfn fn_8019EC60								.endfn fn_8019EC60
```

## Search snapshot /tmp/ecperm/search.log

Last recorded iteration iteration 17365, 2617 errors, score = 80

## Search snapshot /tmp/ecperm/filtered-search.log

Last recorded iteration iteration 3188, 484 errors, score = inf

## Search snapshot /tmp/ecperm34/search.log

Last recorded iteration iteration 12739, 2066 errors, score = 490

## Rejected search lead

The original C++ permuter output-60-1 moved the owner assignment after SpawnActor and used an uninitialized temporary in the call argument. It was rejected for changed behavior. The compile wrapper now requires both initialization offsets to occur before the end of the spawn call as an initial search filter. A winner still requires manual semantic review.

## Research limitations

Alternate callee return declarations, single-word aggregate arguments, and symbol-type probes are diagnostic experiments. They do not establish the true callee ABI or symbol type. Generated C-shaped sources are compiled as C++ through an extern C wrapper. Search scores are separate from the strict verifier.


## Winning production change

```diff
--- pin-free baseline
+++ promoted source
@@ -1,7 +1,7 @@
+struct ActorStorage { char data[0x2F0]; };
 
 extern "C" {
 extern void* lbl_802B6CC0;
-void* __nw__FUi(unsigned int);
 void fn_801F06D0(void*, int);
 void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
 void fn_801936B4(void*, void*);
@@ -9,7 +9,7 @@
 void* fn_8019EC60(char* self, void* arg) {
     char* s = self;
     void* a = arg;
-    char* actor = (char*)__nw__FUi(0x2F0);
+    char* actor = reinterpret_cast<char*>(new ActorStorage);
     fn_801F06D0(actor, 1);
     void* level = *(void**)(s + 0x58);
     volatile char dummy = actor[0x2E9];
```

## Allocation mechanism

Native new ActorStorage allocates exactly 0x2F0 bytes without value-initializing the storage. The compiler RTL adds REG_NOALIAS to the returned pointer. The ordinary external __nw__FUi call lacks that note. With native allocation, the generated instruction order exactly matches retail, including the argument copy and both stores. An inline forwarding operator new restores the old mismatch, corroborating that the compiler-recognized allocation form matters.

The existing per-object symbol-fixup mechanism maps __builtin_new to retail operator new spelling __nw__FUi for fn_8019ec60.o. This maps the allocator call target and leaves instruction order and instruction bytes intact. No compiler flags were changed. The strict verifier and the complete linked DOL checksum validate the resolved call target.

## Final production source

```cpp
struct ActorStorage { char data[0x2F0]; };

extern "C" {
extern void* lbl_802B6CC0;
void fn_801F06D0(void*, int);
void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
void fn_801936B4(void*, void*);

void* fn_8019EC60(char* self, void* arg) {
    char* s = self;
    void* a = arg;
    char* actor = reinterpret_cast<char*>(new ActorStorage);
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

## Final strict assembly comparison

```text
.include "macros.inc"								.include "macros.inc"
.file "fn_8019ec60.cpp"								.file "fn_8019ec60.cpp"

# 0x00000000..0x00000090 | size: 0x90						# 0x00000000..0x00000090 | size: 0x90
.text										.text
.balign 4									.balign 4
									      >	# .text:0x0 | size: 0x0
									      >	.sym gcc2_compiled., local

# .text:0x0 | size: 0x90							# .text:0x0 | size: 0x90
.fn fn_8019EC60, global								.fn fn_8019EC60, global
/* 00000000 00000040  94 21 FF E0 */	stwu r1, -0x20(r1)		      |	/* 00000000 00000034  94 21 FF E0 */	stwu r1, -0x20(r1)
/* 00000004 00000044  7C 08 02 A6 */	mflr r0				      |	/* 00000004 00000038  7C 08 02 A6 */	mflr r0
/* 00000008 00000048  BF 81 00 10 */	stmw r28, 0x10(r1)		      |	/* 00000008 0000003C  BF 81 00 10 */	stmw r28, 0x10(r1)
/* 0000000C 0000004C  90 01 00 24 */	stw r0, 0x24(r1)		      |	/* 0000000C 00000040  90 01 00 24 */	stw r0, 0x24(r1)
/* 00000010 00000050  7C 7D 1B 78 */	mr r29, r3			      |	/* 00000010 00000044  7C 7D 1B 78 */	mr r29, r3
/* 00000014 00000054  7C 9C 23 78 */	mr r28, r4			      |	/* 00000014 00000048  7C 9C 23 78 */	mr r28, r4
/* 00000018 00000058  38 60 02 F0 */	li r3, 0x2f0			      |	/* 00000018 0000004C  38 60 02 F0 */	li r3, 0x2f0
/* 0000001C 0000005C  48 00 00 01 */	bl __nw__FUi			      |	/* 0000001C 00000050  48 00 00 01 */	bl __nw__FUi
/* 00000020 00000060  7C 7E 1B 78 */	mr r30, r3			      |	/* 00000020 00000054  7C 7E 1B 78 */	mr r30, r3
/* 00000024 00000064  38 80 00 01 */	li r4, 0x1			      |	/* 00000024 00000058  38 80 00 01 */	li r4, 0x1
/* 00000028 00000068  48 00 00 01 */	bl fn_801F06D0			      |	/* 00000028 0000005C  48 00 00 01 */	bl fn_801F06D0
/* 0000002C 0000006C  88 1E 02 E9 */	lbz r0, 0x2e9(r30)		      |	/* 0000002C 00000060  88 1E 02 E9 */	lbz r0, 0x2e9(r30)
/* 00000030 00000070  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha		      |	/* 00000030 00000064  3D 20 00 00 */	lis r9, lbl_802B6CC0@ha
/* 00000034 00000074  80 7D 00 58 */	lwz r3, 0x58(r29)		      |	/* 00000034 00000068  80 7D 00 58 */	lwz r3, 0x58(r29)
/* 00000038 00000078  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l	      |	/* 00000038 0000006C  39 29 00 00 */	addi r9, r9, lbl_802B6CC0@l
/* 0000003C 0000007C  98 01 00 08 */	stb r0, 0x8(r1)			      |	/* 0000003C 00000070  98 01 00 08 */	stb r0, 0x8(r1)
/* 00000040 00000080  38 A0 00 00 */	li r5, 0x0			      |	/* 00000040 00000074  38 A0 00 00 */	li r5, 0x0
/* 00000044 00000084  7F C4 F3 78 */	mr r4, r30			      |	/* 00000044 00000078  7F C4 F3 78 */	mr r4, r30
/* 00000048 00000088  91 3E 02 60 */	stw r9, 0x260(r30)		      |	/* 00000048 0000007C  91 3E 02 60 */	stw r9, 0x260(r30)
/* 0000004C 0000008C  93 9E 02 68 */	stw r28, 0x268(r30)		      |	/* 0000004C 00000080  93 9E 02 68 */	stw r28, 0x268(r30)
/* 00000050 00000090  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct |	/* 00000050 00000084  48 00 00 01 */	bl SpawnActor__6CLevelFP6CActorP6CAct
/* 00000054 00000094  81 3E 02 60 */	lwz r9, 0x260(r30)		      |	/* 00000054 00000088  81 3E 02 60 */	lwz r9, 0x260(r30)
/* 00000058 00000098  A8 69 03 18 */	lha r3, 0x318(r9)		      |	/* 00000058 0000008C  A8 69 03 18 */	lha r3, 0x318(r9)
/* 0000005C 0000009C  80 09 03 1C */	lwz r0, 0x31c(r9)		      |	/* 0000005C 00000090  80 09 03 1C */	lwz r0, 0x31c(r9)
/* 00000060 000000A0  7C 7E 1A 14 */	add r3, r30, r3			      |	/* 00000060 00000094  7C 7E 1A 14 */	add r3, r30, r3
/* 00000064 000000A4  7C 08 03 A6 */	mtlr r0				      |	/* 00000064 00000098  7C 08 03 A6 */	mtlr r0
/* 00000068 000000A8  4E 80 00 21 */	blrl				      |	/* 00000068 0000009C  4E 80 00 21 */	blrl
/* 0000006C 000000AC  7F 83 E3 78 */	mr r3, r28			      |	/* 0000006C 000000A0  7F 83 E3 78 */	mr r3, r28
/* 00000070 000000B0  7F C4 F3 78 */	mr r4, r30			      |	/* 00000070 000000A4  7F C4 F3 78 */	mr r4, r30
/* 00000074 000000B4  48 00 00 01 */	bl fn_801936B4			      |	/* 00000074 000000A8  48 00 00 01 */	bl fn_801936B4
/* 00000078 000000B8  7F C3 F3 78 */	mr r3, r30			      |	/* 00000078 000000AC  7F C3 F3 78 */	mr r3, r30
/* 0000007C 000000BC  80 01 00 24 */	lwz r0, 0x24(r1)		      |	/* 0000007C 000000B0  80 01 00 24 */	lwz r0, 0x24(r1)
/* 00000080 000000C0  7C 08 03 A6 */	mtlr r0				      |	/* 00000080 000000B4  7C 08 03 A6 */	mtlr r0
/* 00000084 000000C4  BB 81 00 10 */	lmw r28, 0x10(r1)		      |	/* 00000084 000000B8  BB 81 00 10 */	lmw r28, 0x10(r1)
/* 00000088 000000C8  38 21 00 20 */	addi r1, r1, 0x20		      |	/* 00000088 000000BC  38 21 00 20 */	addi r1, r1, 0x20
/* 0000008C 000000CC  4E 80 00 20 */	blr				      |	/* 0000008C 000000C0  4E 80 00 20 */	blr
.endfn fn_8019EC60								.endfn fn_8019EC60
```

## Gate evidence

```text
OK fn_8019EC60 36/36
build/GJXP51/main.dol: OK
```

## Native allocation RTL excerpt

```text
    (nil)
    (expr_list (use (reg:SI 3 r3))
        (nil)))

(insn 27 25 29 (set (reg:SI 87)
        (reg:SI 3 r3)) -1 (nil)
    (expr_list:REG_NOALIAS (reg:SI 87)
        (nil)))

(insn 29 27 31 (set (reg/v:SI 86)
```

## Additional test results — bitfields

```text
bitfields0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields2 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
bitfields3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
bitfields6 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
bitfields7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

## Additional test results — callcopy

```text
callcopy0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy12 FAIL fn_8019EC60 size 140/144
callcopy13 FAIL fn_8019EC60 size 140/144
callcopy14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy24 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy25 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy26 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy27 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy28 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
callcopy29 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

## Additional test results — copyreturn

```text
copyreturn0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
copyreturn11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

## Additional test results — flag

```text
flag0 FAIL fn_8019EC60 size 136/144
flag1 FAIL fn_8019EC60 size 136/144
flag2 Z:/tmp/ecfocus/flag2.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag2.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag2.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
flag3 Z:/tmp/ecfocus/flag3.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag3.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag3.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
flag4 FAIL fn_8019EC60 size 136/144
flag5 FAIL fn_8019EC60 size 136/144
flag6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
flag7 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
flag8 FAIL fn_8019EC60 size 136/144
flag9 FAIL fn_8019EC60 size 136/144
flag10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
flag11 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
flag12 FAIL fn_8019EC60 size 136/144
flag13 FAIL fn_8019EC60 size 136/144
flag14 Z:/tmp/ecfocus/flag14.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag14.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag14.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
flag15 Z:/tmp/ecfocus/flag15.cpp: In function `void * fn_8019EC60(char *, void *)':
Z:/tmp/ecfocus/flag15.cpp:16: conversion from `volatile Flag' to `const Flag &' discards qualifiers
Z:/tmp/ecfocus/flag15.cpp:1: in passing argument 1 of `Flag::Flag(const Flag &)'
```

## Additional test results — newexpr

```text
newexpr0 FAIL fn_8019EC60 35/36 first@001c reloc=('R_PPC_REL24', '__nw__FUi')/('R_PPC_REL24', '__builtin_new')
newexpr1 FAIL fn_8019EC60 35/36 first@001c reloc=('R_PPC_REL24', '__nw__FUi')/('R_PPC_REL24', '__builtin_new')
newexpr2 FAIL fn_8019EC60 33/36 first@001c reloc=('R_PPC_REL24', '__nw__FUi')/('R_PPC_REL24', '__builtin_new')
newexpr3 FAIL fn_8019EC60 33/36 first@001c reloc=('R_PPC_REL24', '__nw__FUi')/('R_PPC_REL24', '__builtin_new')
newexpr4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
newexpr5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
newexpr6 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
newexpr7 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
```

## Additional test results — qualifiers

```text
qual0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual1 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual3 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual5 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual7 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual9 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual11 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual13 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual15 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual17 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual18 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual19 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual20 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual21 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual22 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual23 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual24 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual25 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual26 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual27 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual28 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual29 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual30 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual31 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual32 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual33 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual34 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual35 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual36 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual37 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual38 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual39 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual40 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual41 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual42 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual43 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual44 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual45 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual46 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual47 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual48 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual49 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual50 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual51 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual52 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual53 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual54 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual55 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual56 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual57 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual58 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual59 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual60 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual61 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual62 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual63 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual64 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual65 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual66 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual67 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual68 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual69 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual70 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual71 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual72 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual73 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual74 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual75 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual76 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual77 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual78 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual79 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
qual80 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
```

## Additional test results — refs

```text
refs0 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs1 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs2 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs3 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs4 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs5 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs6 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs7 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs8 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs9 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs10 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs11 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs12 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs13 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs14 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs15 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs16 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs17 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs18 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs19 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs20 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs21 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs22 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs23 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs24 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs25 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs26 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs27 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs28 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs29 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
refs30 FAIL fn_8019EC60 33/36 first@0044 reloc=None/None
refs31 FAIL fn_8019EC60 34/36 first@0044 reloc=None/None
```

## Additional test results — wide

```text
wide0 FAIL fn_8019EC60 size 148/144
wide1 FAIL fn_8019EC60 size 148/144
wide2 FAIL fn_8019EC60 size 148/144
wide3 FAIL fn_8019EC60 size 148/144
wide4 FAIL fn_8019EC60 size 156/144
wide5 FAIL fn_8019EC60 size 156/144
wide6 FAIL fn_8019EC60 size 156/144
wide7 FAIL fn_8019EC60 size 156/144
wide8 FAIL fn_8019EC60 size 168/144
wide9 FAIL fn_8019EC60 size 168/144
wide10 FAIL fn_8019EC60 size 168/144
wide11 FAIL fn_8019EC60 size 168/144
wide12 FAIL fn_8019EC60 size 148/144
wide13 FAIL fn_8019EC60 size 148/144
wide14 FAIL fn_8019EC60 size 148/144
wide15 FAIL fn_8019EC60 size 148/144
wide16 FAIL fn_8019EC60 size 156/144
wide17 FAIL fn_8019EC60 size 156/144
wide18 FAIL fn_8019EC60 size 156/144
wide19 FAIL fn_8019EC60 size 156/144
wide20 FAIL fn_8019EC60 size 192/144
wide21 FAIL fn_8019EC60 size 192/144
wide22 FAIL fn_8019EC60 size 192/144
wide23 FAIL fn_8019EC60 size 192/144
```

Search stopped after the strict winner was found. /tmp/ecperm/search.log — iteration 17365, 2617 errors, score = 80.

Search stopped after the strict winner was found. /tmp/ecperm/filtered-search.log — iteration 10211, 1580 errors, score = inf.

Search stopped after the strict winner was found. /tmp/ecperm34/search.log — iteration 20078, 3321 errors, score = 80.


## Build recovery

The report build encountered a stalled NgcAs child while compiling the unrelated 11-line fn_80164168 stub. Terminating that child allowed the promotion pipeline to complete. A subsequent targeted Ninja cleanup also invalidated the shared wibo dependency, causing a full serial source rebuild. The report and dashboard were regenerated after that rebuild, followed by final DOL and object checks.


## Final checks after serial rebuild

```text
[1/2] LINK build/GJXP51/main.elf
[2/2] DOL build/GJXP51/main.dol
build/GJXP51/main.dol: OK
OK fn_8019EC60 36/36
src/game/fn_8019ec60.cpp 0 asm instructions
TOTAL asm instructions: 0
```

Candidate compilation must use the object basename fn_8019ec60.o for automatic per-object symbol fixups. The production Ninja build does so.
