# Cheats and debug modes left in the game (2026-12-25)

Asked by the project owner, for use in the port. Read from our matched source, the data of `main.dol`, the disc survey ([`2026-12-25-disc-survey.md`](2026-12-25-disc-survey.md)) and the PS2 build.
**Nothing here was tried in the running game.** No source was changed. "Data" below means the level, actor and text files of the disc.

| What | GameCube | How to turn it on |
|---|---|---|
| God mode, by a variable | complete | set `lbl_802A7A00` to 1 |
| God mode, saved | complete | set the game history item 130 to 1 |
| Fly mode (no collision) | complete | set `lbl_802A7A04` to 1, then press L and R together |
| Bungie-head, Balloon-head | names only | nothing to turn on |
| Debug menus, test bot | removed; in the PS2 build | must be written again |

No button code for the player was found. The retail game never sets any of these switches, as far as the code and the data show.

## God mode

`HandleDamage__13CPlayerObjectFR11CDamageInfoi` (0x80175BFC, `fn_80175bfc.cpp`) ignores the damage when one of these is not zero:

- **`lbl_802A7A00`** (`int`, 0x802A7A00, 0 at the start). The PS2 name is `m_bPlayerIsInvincible__13CPlayerObject` (proposal, high). Two more places read it: `BounceAndDamage` of `CCreature` and `Update` of `CBlastBug`, so creatures also
  treat the player as invulnerable. No code writes it.
- **History item 130 of `Game.hst`**, "Player is invincible (save)": 1 is invincible. `Setup` of the player keeps the item at offset 1464 and `HandleDamage` reads it with `HistoryItemValue`. "(save)" means that it goes into the save file.
  No level or actor file refers to it. Item 129, "Cheats on (save)", stands beside it, and neither code nor data was found that uses it.

The variable is the better choice for a port: it covers more places and does not change a save file. Falls and other ways to die that do not go through `HandleDamage` were not checked.

## Fly mode

Player mode 27, `FLY` in the mode table (0x80277FAC): `FlySetup` 0x8016D41C, `FlyAdvance` 0x8016D55C, `FlyExit` 0x80193CC4. All are matched.

- **Start and stop:** `fn_80196764`. It is `HandleFlyModeJustStarted__13CPlayerObjectFff` of the PS2 build (same code, same row of the button table; not renamed yet). It is row 8 of the player's button table `lbl_80279B6C`, with the mask 0xA0.
  It enters mode 27, or goes to mode 1 when the player flies already.
- **Two conditions:** `lbl_802A7A04` (`int`, 0x802A7A04, 0 at the start, no writer found) is not zero, and the power level is below the power limit (`VexxPowerLevel` < `VexxPowerLimit`, items 96 and 97 of `Game.hst`). So it does nothing with full power.
- **What it does:** turns off collision, stepping and the fireball mode, and leaves the water. The player goes through walls. `HandleDamage` ignores damage in mode 27.

Controls, from the button map of the pad in `main.dol` (L 0x20, R 0x80, A 0x1000, B 0x2000) and the action numbers that `FlyAdvance` asks for:

| Input | Effect |
|---|---|
| L and R together | start or stop |
| Stick | move |
| R / L | up / down |
| B held | 4 times the speed |
| A held | moves along the axes of the world, without a turn of the player |

That both L and R must be down (and not one of them) is read from the mask, not proved in the button handler. The speeds are the player parameters `fFlyVerticalVelocity` and `fMaxHVelocityFly`.

In the PS2 build the debug menu "Player" switches the same variable as "Enable Fly Mode".

## Cheat list

`Cheat.hst` has two items: 1 "Bungie-head (persistent)" and 2 "Balloon-head (persistent)". `CheatHistory__11CJinxedGameCFv` loads the list at the start of the game. No level or actor file refers to it, and no code was found that reads an item.
What the two should do is a guess (the shape or the movement of the head). A port has to write them.

## Debug menus (PS2 build only)

The names of the functions are in `vexx_ps2_funcs.tsv`; read them with `tools/names/ps2_disasm.py`. It is not known whether that build is the retail one.

- **Opening:** `UpdateSelectMenuCheck__11CJinxedGameFv` runs every frame. While Select is held it counts, and after 10 updates it calls `PresentDebugSelectMenu`, which puts a menu level on top.
- **`CDebugSelectMenu`:** "Debug" and "Player", then the standard entries "Select level", "Warnings", "Controller" and "Automated test".
- **`CPlayerDebugMenu`:** "Player states" and "Enable Fly Mode". **`CMainDebugMenu`:** "Follow test path". The common menu has "Fps detail", "Warnings" and "Tester level".
- **`CAutomatedTestDebugMenu`:** changes the level every few seconds (in order, reverse or random, from a list) and presses buttons by itself ("Rapid tap" to "Occasional long hold", stick directions, Start).
- **GameCube:** `LoadDebugFrontEndLevel__5CGameFv` (0x80042FE4) is an empty function. On PS2 it opens `CLevelSelectDebugMenu`. The other debug menus are gone; the widgets that they were built from are still used by the game.

## For the port

1. God mode: one switch for `lbl_802A7A00`.
2. Fly mode: one switch for `lbl_802A7A04`. The buttons and the mode need no new code. Think about the power condition: with full power the buttons do nothing.
3. Level select: the PS2 menus show what it did, but the port needs its own.
4. Bungie-head and Balloon-head: new code, with the old names.

First step for each: set the variable in an emulator or in the port and see whether it does what the code says.
