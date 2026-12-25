// Vexx (GJXP51) - Dolphin SDK: audio mixer shutdown
// Range: 0x80017560 - 0x80017594
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
// 0x80017560: stop the mixer
// Name from the official library, identified by use; not in the PS2 symbols.
void AXQuit() {
    fn_800176D4();
    fn_80019D58();
    fn_80019110();
    fn_80017B40();
    fn_80018608();
    fn_80018C84();
}
}
