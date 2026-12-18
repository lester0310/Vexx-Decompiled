# `CPlayerObject::HandleFirstPersonToggle` match

- Date: 2026-11-11
- Unit: `cplayerobject_handlefirstpersontoggle`
- Address: `0x80196990` (size `0x90`)

## Recovered source

The function reads the physics/safe-pointer word at `0x144`, tests the
pointed-to object type against two ids, then falls back to the
`0xBDC` flag. The retail compiler materialises the pointer null test once
(`subfic`/`adde`) and reuses the condition code, which only happens when
the test is kept in a named `bool` that is live across the two loads.

The branch layout also matters: the `FirstPersonOff` block must be the
fall-through path of the final test. Expressing it as `goto` to a label
placed after the else block makes GCC move the block to the end of the
function, so the final condition is inverted (`== 0` branches to the
continuation) and the matched block sits inline.

```cpp
void HandleFirstPersonToggle__13CPlayerObject(void* self) {
    void* p = *(void**)((char*)self + 0x144);
    void* q = p;
    bool isNull = (p == 0);
    int t1 = 0;
    int t2;
    if (!isNull) t1 = *(int*)q;
    if (t1 == 26) goto off;
    t2 = 0;
    if (!isNull) t2 = *(int*)q;
    if (t2 == 215) goto off;
    if (*(int*)((char*)self + 0xBDC) == 0) goto cont;
off:
    FirstPersonOff__13CPlayerObject(self);
    goto end;
cont:
    if (fn_80177690(self)) fn_80177E28(self);
end:
    ;
}
```

## Symbol normalisation

`symbols.txt` used the demangled definition name
`CPlayerObject::HandleFirstPersonToggle`, which the assembler cannot emit.
Renamed to the compiler spelling at the same address:

```
HandleFirstPersonToggle__13CPlayerObject = .text:0x80196990;
```

## Verification

- `36/36` instructions, `144/144` `.text` bytes, `outside_relocs=0`.
- ObjDiff: `100.0%`, `complete: true`, `144/144` code bytes.
- `asmcheck`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`.
