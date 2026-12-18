# `fn_80198EB4` and `fn_80198EE8` global block copy

The retail listings copy three consecutive words from the 12-byte global `lbl_8031E410` into the receiver starting at offset `0x37E0`.

- `fn_80198EB4` copies the three words and returns.
- `fn_80198EE8` first clears the word at `this + 0xFBC`, then copies the same three words.

The C++ sources now perform those operations with 32-bit loads/stores, matching the instruction data flow. The two objects remain `NonMatching`; no byte comparison or dashboard update was performed.
