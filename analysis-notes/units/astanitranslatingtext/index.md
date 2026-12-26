# AstaniTranslatingText

- **Source:** `src/game/AstaniTranslatingText.cpp`, with `widget_class.hpp` (`CWidget` on the real `CActor`). INFERRED: the file name, from the class.
- **Range:** 0x80159E28-0x8015A148, 6 functions; `.rodata` 0x80274FD8-0x802750BC
- **Status:** Matching, 6/6

## Attempts

- 2026-12-25: joined from 6 units (`astani_decode_char`, `astani_text_factory`, `astani_text_ctor`, `astani_char_spacing`, `astani_line_wrap`, `astani_scroll_offset`; those names were wrong).
  No exception. The method table is compared with retail.
  - The small functions are `inline` and stand before `Render`: the text of `PrepareTextId` is before the constants of `Render` in `.rodata`.
  - `widget.cpp` still has its own older form of `CWidget`.
