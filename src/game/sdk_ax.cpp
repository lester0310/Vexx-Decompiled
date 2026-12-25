// Vexx (GJXP51) - Dolphin SDK: audio mixer shutdown
// Range: 0x80017560 - 0x80017594
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_ax_types.hpp"

extern "C" {
// 0x80017560: stop the mixer
// Name from the official library, identified by use; not in the PS2 symbols.
void AXQuit() {
    __AXAllocQuit();
    __AXVPBQuit();
    __AXSPBQuit();
    __AXAuxQuit();
    __AXClQuit();
    __AXOutQuit();
}
}
