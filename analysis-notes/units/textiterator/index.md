# TextIterator

- **Source:** `src/game/TextIterator.cpp`, on the real `CActor`, with `widget_class.hpp`. INFERRED: the file name, from the class.
- **Range:** 0x801A0618-0x801A0C3C, 7 functions; `.rodata` 0x8027DC10-0x8027DDC8
- **Status:** Matching, 7/7

## Attempts

- 2026-12-25: joined from 7 units (`text_iterator_cause`, `_step`, `_init`, `_parse`, `_token`, `_setup`, `_ctor`). No exception. The method table is compared with retail, the property table is in the source.
  - `HandleCause` starts at 0x801A0618; the list of source files had left it out.
  - The order of the texts in `.rodata` (Done, More, the warning, Next, Set) shows that `Next` and `SetText` were functions of their own, expanded in `HandleCause`.
  - `BuildTextIdList`: `Number() == 0 ? 1 : Number()` reads the number twice in the source; a local gives 72/74 or less.
  - The names of the two text properties are in structs: GCC would keep a second copy of a plain array.
  - The linker script had an alias for the constructor of the vector, only for the old piece. It is gone.
  - The units `text_iterator_advance`, `_seek`, `_format` and `_render` belong to `CTextMessageHandler`, not to this class.
