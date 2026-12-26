# JinxedCamera

- **Source:** `src/game/JinxedCamera.cpp` (the file name is from the PS2 build), `src/game/camera.hpp`, `src/game/free_follow_camera.hpp`
- **Range:** 0x801AB340-0x801ACD80, 50 functions; `.rodata` 0x80280DF0-0x80281014
- **Status:** Matching, 50/50
- **Class:** `CJinxedCamera`, 2024 bytes, derives from `CThirdPersonCamera`

## Attempts

- 2026-12-25: joined from 50 units (`fn_801ab340` to `fn_801acd54` and five named ones) and written as one class. 34 of 50 functions exact in the first compile, 50 of 50 after six rounds. No exception.
  - The order of the functions is the retail order. The static initializer (`fn_801AC044`) stands in the middle, so it is an ordinary function here, as in `Sliph`; the compiler would write it at the end.
  - `m_CameraJoystickActions` (0x80280DF0) is the action table of the joystick, with pointers to members. The PS2 build has the same four entries. It names `HandleJoystickCameraControlAxes`, `HandleCameraChaseJustStarted`
    and `HandleCameraLockInPlace`.
  - `FollowBehavior` is 0x801ACA04. Until now 0x80050624 had this name; it returns the flags of a level.
  - `AdvanceFirstPerson`: retail copies the two positions anew for each use, addressed from the stack pointer. A getter that returns a `vector3` by value gives that; a local variable or a by-value parameter does not.
  - `HandleJoystickCameraControlAxes`: the limit and the scale of the dead zone are `const float` locals. With plain `float` locals the constants load at other places.
  - `CCosineInterpolation` has a constructor that sets its five numbers to 0. `CBlendedCamera` and `CCameraBehavior` use it too.
  - Still without a name: `fn_801ABF44`, `fn_801AC6D0` and `fn_801ACC84`. The PS2 build has no such functions.
