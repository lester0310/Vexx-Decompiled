# ScreenSlash

- **Source:** `src/game/ScreenSlash.cpp`, on the real `CActor`. INFERRED: the file name, from the class.
- **Range:** 0x8015EE80-0x8015EFA4, 6 functions; `.rodata` 0x802758A8-0x80275940 (only the usual strings)
- **Status:** Matching, 6/6

## Attempts

- 2026-12-25: joined from 6 units (`fn_8015ee80` to `fn_8015ef48`). No exception.
  - `#pragma interface` stands before the class. Without it GCC emits the method table and a separate copy of the inline constructor, and retail has no such copy.
    So the build does not compare the table. Compared by hand (`vtab.py`): the slots 2, 5, 6, 49 and 91 are the overrides, as in the class.
- 2026-12-25 (later): the constructor is a template now and the `#pragma interface` is gone, as in `GameHUD`. So the build compares the method table with retail. 6/6.
