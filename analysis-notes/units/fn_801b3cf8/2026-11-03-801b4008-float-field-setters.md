# Actor float field setters at `+0x384`

- `fn_801B3CF8` (`0x801B3CF8`–`0x801B3D08`) loads `lbl_80281EC0` and stores it at object offset `0x384`.
- `fn_801B4008` (`0x801B4008`–`0x801B4018`) loads `lbl_80281ED4` and stores it at object offset `0x384`.
- Both retail bodies are a constant load, one float store, and return. Source units remain `NonMatching` pending ProDG compilation and byte comparison.
