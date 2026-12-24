# player_ledge_grab

- status: matched
- score: 1/1 (`fn_801690A8`, 690 instructions)

PS2 name `CPlayerObject::Update` (high): what the player does in each frame. The old name of the unit and the old source (a ledge grab) are wrong. Built with `-mps-float`.

## Attempts

- 2026-12-24: written from the retail code, exact, no exception. What it needed after the first draft (690/690 instructions, about 60 differ):
  - `IsNull(mode) ? 0 : mode->id` with an inline `IsNull`, used three times: the result of the test stays in a register.
  - `float scale = 1.0f; if (condition) { scale = ratio; dt *= scale; }`: the 1.0 is in the constants but in no instruction there. `dt *= condition ? ratio : 1.0f`
    gives the same code, but no constant at that place (the image check found this; `verify_unit.py` does not compare the constants of an open unit).
  - `speed *= 1.0f / dt` instead of an inline `/=`: the constant and the division move before the subtraction.
  - The order of the stores before `CActor::Update` and in the two short blocks (found with a search over the orders).
