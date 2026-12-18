# `text_iterator_seek` and `text_iterator_render` matches

- Date: 2026-11-11
- Units: `text_iterator_seek` (`0x801A0D74`, size `0xB8`),
  `text_iterator_render` (`0x801A0F64`, size `0xC4`)

## `fn_801A0D74` (seek)

Walks the global `m_Messages__19CTextMessageHandler` vector backwards. For
each message whose field at `0x58` matches the iterator's own `0x58`, it
dispatches the virtual method at vtable `+0x2D8/+0x2DC` with argument `3`
and then erases that slot from the vector.

Two source details drive the exact code:

- Keeping the index in `idx = i - 1` for the element load while the erase
  uses `+ (i - 1)` (parenthesised) makes GCC fold the byte offset into
  `i*4 - 4` and add the base last.
- Introducing a pointer local `char** p = begin + idx; char* msg = *p;`
  makes GCC emit `lwzx r11,r11,r9` (base first) instead of the
  index-first form it produces for direct `begin[idx]` subscripts.

```cpp
void fn_801A0D74(void* self) {
    if (m_Messages__19CTextMessageHandler != 0) {
        char* h = (char*)m_Messages__19CTextMessageHandler;
        int n = (int)(*(char**)(h + 8) - *(char**)(h + 4)) >> 2;
        for (int i = n; i != 0; i--) {
            int idx = i - 1;
            char** p = *(char***)((char*)m_Messages__19CTextMessageHandler + 4) + idx;
            char* msg = *p;
            if (*(int*)((char*)self + 0x58) == *(int*)(msg + 0x58)) {
                if (msg != 0) {
                    char* vtbl = *(char**)(msg + 0x260);
                    short delta = *(short*)(vtbl + 0x2D8);
                    void (*fn)(void*, int) = *(void (**)(void*, int))(vtbl + 0x2DC);
                    fn(msg + delta, 3);
                }
                fn_80253484(m_Messages__19CTextMessageHandler,
                            *(char***)((char*)m_Messages__19CTextMessageHandler + 4) + (i - 1));
            }
        }
    }
}
```

## `fn_801A0F64` (render / font init)

Initialises eleven objects into the `lbl_8031FDE0` table: allocates `0x50`
bytes, constructs with `fn_8012FF64(mem, 1)`, stores field `0x14 = 4`, makes
a three-argument virtual call at vtable `+0x20/+0x24` with the string from
`lbl_802A7988[i]`, then resets fields `0x40` (twice) and `0x10`. The
`lbl_802A7B90` flag guards the one-shot setup.

Passing `lbl_8031FDE0[i]` (rather than the local `obj`) to the virtual
call is required: the retail code reloads the table entry before the
dispatch.

```cpp
void fn_801A0F64(void) {
    if (lbl_802A7B90 != 0) return;
    for (int i = 0; i < 11; i++) {
        void* mem = __nw__FUi(0x50);
        void* obj = fn_8012FF64(mem, 1);
        lbl_8031FDE0[i] = obj;
        *(int*)((char*)obj + 0x14) = 4;
        VCall20(lbl_8031FDE0[i], 0, lbl_802A7988[i]);
        *(int*)((char*)lbl_8031FDE0[i] + 0x40) = 0;
        *(int*)((char*)lbl_8031FDE0[i] + 0x40) = 1;
        *(int*)((char*)lbl_8031FDE0[i] + 0x10) = 0;
    }
    lbl_802A7B90 = 1;
}
```

## Verification

- seek: `47/47` instructions, `188/188` bytes, `outside_relocs=0`.
- render: `49/49` instructions, `196/196` bytes, `outside_relocs=0`.
- ObjDiff: `100.0%` / `complete: true` for both.
- `asmcheck`: 0 asm instructions for both.
- `ninja build/GJXP51/main.dol` then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`.
