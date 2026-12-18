# `fn_801A46F0`–`fn_801A7644` float constant getters

Nine short retail functions each load a named rodata float into `f1` and return. The source mappings now match the assembly:

| Function | Float symbol |
| --- | --- |
| `fn_801A46F0` | `lbl_8027FB3C` |
| `fn_801A476C` | `lbl_8027FB4C` |
| `fn_801A4808` | `lbl_8027FB60` |
| `fn_801A4D50` | `lbl_8027FC00` |
| `fn_801A4E9C` | `lbl_8027FC28` |
| `fn_801A4FA4` | `lbl_8027FC50` |
| `fn_801A4FB0` | `lbl_8027FC54` |
| `fn_801A75C0` | `lbl_80280154` |
| `fn_801A7644` | `lbl_80280168` |

Each C++ function returns its corresponding external `const float`. All nine routines compile with ProDG 3.9.3 to 12 bytes (`lis`, `lfs`, `blr`) with 2 relocations, matching retail text and relocations exactly. All nine objects are promoted to `Matching`.
