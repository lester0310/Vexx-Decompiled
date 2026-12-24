---
unit: x_std_strings
status: matched
score: 9/9
updated: 2026-12-24
---

# x_std_strings

`x_std::strings`, a list that owns its strings. 0x8013AD14-0x8013B0B8. The unit `x_strings` is something else.

## Attempts

- 2026-12-24: 9/9, promoted. The vector is a member, not a base class (its destructor is called with 2 and the object is freed after it). `fn_8013AF34` needs `delete text; text = 0;` (playbook). Members of a class that are defined in the same file cannot have `__asm__` labels: the compiler stops without a message. Use `tools/sym_fixups.json`.
