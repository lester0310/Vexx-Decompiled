# Actor collision enable forwarders

- `fn_801B44C8` (`0x801B44C8`–`0x801B44EC`), `fn_801B52E0` (`0x801B52E0`–`0x801B5304`), `fn_801B542C` (`0x801B542C`–`0x801B5450`), and `fn_801B5988` (`0x801B5988`–`0x801B59AC`) each call `SetCollides__6CActorFi(this, 1)`.
- The retail bodies all save/restore the link register around the call, set argument 2 to `1`, then return. Source units remain `NonMatching` pending ProDG compilation and byte comparison.
