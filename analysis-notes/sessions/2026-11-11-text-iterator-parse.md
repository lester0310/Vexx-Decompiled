# `CTextIterator::ParseProperty` match

- Date: 2026-11-11
- Unit: `text_iterator_parse`
- Address: `0x801A0AD8` (size `0x8C`)

## Recovered source

The function is a three-way property parser: it first asks the text file
parser for the `lbl_8027DC98` property, then a compound property on
`self + 0x26C`, then a fallback handler. Each success sets the return
value to `1`.

```cpp
int ParseProperty__13CTextIteratorP9CProperty(void* self, void* prop) {
    int ret = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(prop, self, lbl_8027DC98) != 0) {
        ret = 1;
    } else if (fn_800827C4((char*)self + 0x26C, prop, lbl_8027DCD8, lbl_8027DCE0) != 0) {
        ret = 1;
    } else if (fn_800C9194(self, prop) != 0) {
        ret = 1;
    }
    return ret;
}
```

## Symbol normalisation

`symbols.txt` used the demangled definition name
`CTextIterator::ParseProperty`. Renamed to the compiler spelling at the
same address:

```
ParseProperty__13CTextIteratorP9CProperty = .text:0x801A0AD8;
```

## Verification

- `35/35` instructions, `140/140` `.text` bytes, `outside_relocs=0`.
- ObjDiff: `100.0%`, `complete: true`, `140/140` code bytes.
- `asmcheck`: 0 asm instructions.
- `ninja build/GJXP51/main.dol` then
  `sha1sum -c config/GJXP51/build.sha1`: `build/GJXP51/main.dol: OK`.
