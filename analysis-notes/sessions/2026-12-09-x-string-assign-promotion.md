# x_string_assign promotion — 2026-12-09

First promotion toward the requested five-of-ten recovery goal.

Recovered all three functions from retail code: the five-argument replacement helper, assignment from another string, and assignment from a C string. The earlier scaffold only reserved/copied memory and omitted replacement and callback allocation paths.

The replacement helper clamps removal through the retail min/max helpers, shifts the tail for insertion or erasure, copies source data, terminates the buffer and updates length. Its shared frame fixes address-taken removal/shrink/zero/tail offsets. Read the string length before copying the removal parameter into that frame: this preserves retail prologue scheduling. Keep a separate local shrink amount before its guard, so combine emits the retail neg-dot instruction and the zero guard survives.

Both assignment operators inline the retail growth path: test capacity, delete the old allocation, choose the default/custom allocator, initialize the length/capacity header, and copy the terminating NUL. Compute the allocation request once before dispatch; writing `n+19` separately in both branches generates an extra instruction. C-string null assignment uses the deallocation callback/default deletion path and resets empty data.

Verification under stock ProDG 3.9.3, unchanged flags:

- fn_80014AE8: 114/114
- __as__Q25x_std6stringFRCQ25x_std6string: 53/53
- __as__Q25x_std6stringFPCc: 73/73
- asmcheck: 0 assembly instructions
- DOL SHA-1: 8b48e23a123a4a5509f5ee924bda11bfc780b76e, OK
- report and dashboard regenerated

Isolated winning source: /tmp/opencode/cands/x_string_assign_prologue4_0_1/x_string_assign.cpp. Original source backup: /tmp/vexx-ten/x_string_assign.before.cpp. Other working-tree changes preserved.
