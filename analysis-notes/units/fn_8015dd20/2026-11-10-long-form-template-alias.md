# `fn_8015DD20` list-destructor with long-form template symbol

- Target: `0x8015DD20`, `0xA8` (`168`) bytes
- Source: `src/game/fn_8015dd20.cpp`
- Retail summary: install the vtable, drain an `x_std::list<CScreenSprite*>`
  while `empty()` is false (deleting each sprite and erasing the node), then
  call the base destructor and two cleanup helpers.
- Recovered behavior:

  ```cpp
  void fn_8015DD20(void* self, int flag) {
      *(void***)((char*)self + 0x260) = lbl_802B30B8;
      x_std::list<CScreenSprite*>* list =
          (x_std::list<CScreenSprite*>*)((char*)self + 0x268);
      while (!list->empty()) {
          IThing* sprite = *(IThing**)fn_8024FADC(list);
          if (sprite) delete sprite;
          fn_8024FAE8(list);
      }
      fn_8015DDC8(self);
      fn_8001166C((char*)self + 0x2a8, 2);
      fn_80208EA0(self, flag);
  }
  ```

## Key finding: long-form template mangling

The retail object calls the list predicate under the long-form symbol

```
empty__Q25x_std60list<P13CScreenSprite,Q25x_std27allocator>CFv   @ 0x8024FACC
```

The project compiler (ProDG 3.9.3, SN BUILD v1.76) always emits a squashed
name for the same declaration:

```
empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator
```

This is independent of `-fsquangle` / `-fno-squangle`,
`-fname-mangling-version-0/1`, `-fnew-abi` / `-fno-new-abi`; all variants keep
the `t4list2Z...` encoding. An `__asm__("...")` alias on the declaration makes
`cc1plus` emit the long name, but the assembler then silently fails on the
unquoted `<`, `,` characters, so source-level aliasing is not usable.

Because the retail long-form symbol already resolves to `0x8024FACC` through
`config/GJXP51/symbols.txt`, the squashed reference is bound to the same
address with a linker alias in `config/GJXP51/ldscript.ld`:

```
PROVIDE (empty__CQ25x_stdt4list2ZP13CScreenSpriteZQ25x_std9allocator = 0x8024FACC);
```

This is the "verified linker alias" permitted by the Phase 2 audit: the symbol
value is fixed by retail data and only the compiler-side spelling differs.

## Verification

- `.text`: `168/168` bytes; the four differing bytes are all inside relocation
  fields, none outside them.
- External relocations identical in order and target except the mangled
  `empty` call, which the alias resolves to the retail `0x8024FACC` address.
- ObjDiff: `168/168` code bytes, fuzzy `100.0%`, unit `complete: true`.
- `python3 tools/asmcheck.py game/fn_8015dd20`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` with the unit promoted to `Matching`, then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`
  (retail SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`).
- Dashboard refreshed: 1077 / 1936 configured game units `Matching`.
