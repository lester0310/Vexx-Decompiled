# `fn_801B38A0`–`fn_801B5714` data pointer getters

Recovered four leaf wrappers from the retail listing in `build/GJXP51/asm/auto_01_801A7BDC_text.s`:

| Function | Return address | Listing behavior |
| --- | --- | --- |
| `fn_801B38A0` | `lbl_80281720` | `lis`/`addi` address construction in `r3`; `blr` |
| `fn_801B38AC` | `lbl_802816D0` | `lis`/`addi` address construction in `r3`; `blr` |
| `fn_801B5708` | `lbl_80281D80` | `lis`/`addi` address construction in `r3`; `blr` |
| `fn_801B5714` | `lbl_80281D54` | `lis`/`addi` address construction in `r3`; `blr` |

The data symbols and their addresses are present in `config/GJXP51/symbols.txt`. The corresponding function pointers also appear in `build/GJXP51/asm/auto_04_802A678C_data.s`, consistent with callable pointer-returning accessors. Each source routine now returns the matching symbol address as `void *`. All four objects remain `NonMatching`; no compiler byte comparison or promotion was performed.
