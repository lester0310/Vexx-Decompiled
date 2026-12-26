---
unit: string_group
status: matched
score: 9/9
updated: 2026-12-24
---

# string_group

`CStringHash`, `CStringGroup` and `CIndexedStringGroup` (0x800AD6C0-0x800ADB3C): the hash of a name without regard to case, and strings kept one after another in one text. `CNamedStringHash` and the field names are guesses.

## Attempts

- 2026-12-24: 9/9 from nothing. What mattered: the hash loop runs on a copy of the parameter; the capacity is read after the size is computed (`Grow`); `const` for the offset in the indexed `Add`.

The source file was `string_group.cpp` until 2026-12-26; it is `IndexedStringGroup.cpp` now.
