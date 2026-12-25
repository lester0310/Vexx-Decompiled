// Vexx (GJXP51): game_controllers_front
// Range: 0x80044584 - 0x80044618 (148 bytes, 4 functions).
#include "game/scene_level_management_decls.hpp"

extern "C" {
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void __vd__19CGameClassAllocatorFPv(int argument0) {
    if (_g_GameAllocator == 0) {
        if (argument0 != 0) {
            operator delete[](reinterpret_cast<void*>(argument0));
        }
    } else {
        _g_GameAllocator->Slot3(argument0);
    }
}

void fn_800445DC() {
}

void fn_800445E0() {
    // INFERRED (approved exception, see AGENTS.md): retail reserves 32 bytes of the stack here and does nothing else. What stood here left no
    // instructions; the type is a guess. A port can drop it.
    char unused[32];
}

void fn_800445EC() {
    fn_80044488(1, 65535);
}
}
