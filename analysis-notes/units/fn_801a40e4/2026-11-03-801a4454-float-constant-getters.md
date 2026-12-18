# `fn_801A40E4`–`fn_801A4454` float constant getters

Eleven short retail routines each load one `float` from a named rodata symbol into `f1` and return. The recovered mapping is:

| Function | Float symbol |
| --- | --- |
| `fn_801A40E4` | `lbl_8027FA60` |
| `fn_801A421C` | `lbl_8027FA90` |
| `fn_801A42E8` | `lbl_8027FAB4` |
| `fn_801A42F4` | `lbl_8027FAB8` |
| `fn_801A440C` | `lbl_8027FAE0` |
| `fn_801A4418` | `lbl_8027FAE4` |
| `fn_801A4424` | `lbl_8027FAE8` |
| `fn_801A4430` | `lbl_8027FAEC` |
| `fn_801A443C` | `lbl_8027FAF0` |
| `fn_801A4448` | `lbl_8027FAF4` |
| `fn_801A4454` | `lbl_8027FAF8` |

Each source function returns the float referenced by its retail `lfs f1` instruction. All eleven routines compile with ProDG 3.9.3 to 12 bytes (`lis`, `lfs`, `blr`) with 2 relocations, matching retail text and relocations exactly. All eleven objects are promoted to `Matching`.
