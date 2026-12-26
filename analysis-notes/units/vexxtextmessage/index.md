# VexxTextMessage

- **Source:** `src/game/VexxTextMessage.cpp`, with `vexx_text_message.hpp` (the classes) and `message_text.hpp` (library classes). INFERRED: the file name, from the class.
- **Range:** 0x801A0C3C-0x801A330C, 25 functions; `.rodata` 0x8027DDC8-0x8027DFA0
- **Status:** Matching, 25/25

## Attempts

- 2026-12-26: joined from 25 units, on the shared `CActor`. Both method tables are compared with retail. No raw offsets are left.
  - The four units `text_iterator_advance`, `_seek`, `_format`, `_render` were misnamed: they are the constructor of `CTextMessageHandler` (0x801A0C3C), `DeleteMessages`, `Reset` (slot 66 of the method table proves the name) and `LoadButtons` (the other two names are INFERRED).
  - **For the review of the owner:** the constructor and `Reset` set `m_width` twice (360). Without the second assignment 72 of 78 instructions match; about 60 other forms gave at most 73.
    The old units had the same trick. The second assignment leaves no instruction and changes nothing.
  - `_g_Game->m_fonts` in a local before the two static sizes are set: 76 to 78 of 78.
  - The initial values stand in the constructor and in `Reset` each. In a shared inline function the constants load late (33/78).
  - `operator[]` of the font list and of the message list, not `begin()[i]`: gives the base register first in `lwzx`.
