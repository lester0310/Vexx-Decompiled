# CommonSelectMenu

- **Source:** `src/game/CommonSelectMenu.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800EEB20-0x800EED68; `.rodata` 0x80269F90-0x8026A040; `.data` 0x802A6328-0x802A6330
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`text_message.hpp`, on `CWidget`); the method table (0x802AE630, 904 bytes) comes from our source. All functions exact, no exception. The class is `CTextMessage`, not `CCommonSelectMenu`: the constructor has that name in retail's symbols, and the PS2 build has `HandleTimer`, `Update`, `Render` and `m_Messages` of `CTextMessage`. The wrong symbols are paired by hand until they are renamed. Corrected in `widget_class.hpp`: 664 and 668 are both horizontal (place in the parent, shift in parts of its own size), 672 and 676 both vertical.
