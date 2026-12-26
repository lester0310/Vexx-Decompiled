# Sun

- **Source:** `src/game/Sun.cpp`, on the real `CActor`. The file name is from the class.
- **Range:** 0x801AAB50-0x801AB340, 8 functions; `.rodata` 0x80280BE8-0x80280D80
- **Status:** Matching, 8/8

## Attempts

- 2026-12-25: joined from 8 units (`csun_setup`, `fn_801aac70` to `fn_801ab2e4`). No exception. The property table and the method table are in the source or compared with retail.
  - The clock is the day clock of the level (hours, minutes, seconds), not a music clock as the old piece said: without a period of its own the sun goes round once a day.
  - `Setup`: the quaternion needs a constructor that sets its values; assignments in the function keep the constants before the stores.
  - `UpdatePosition`: `PitchOf(v)` and `YawOf(v)` as inline functions that take the vector. The old `do { } while (0)` and the volatile reads are gone.
  - `Initialize`: `li r0,-95` for the byte 161 comes from an inline function with an `int` parameter; a direct assignment gives `li r0,161`.
  - `ParseProperty` has no `return` before the call of the base class. With one, the branches come out the other way round.
