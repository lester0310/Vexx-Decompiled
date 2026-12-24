// Vexx (GJXP51): game_controllers_front
// Range: 0x80044584 - 0x80044618 (148 bytes, 4 functions). Functions marked "not written yet" are empty stubs.
#include "game/scene_level_management_decls.hpp"

extern "C" {
void fn_80044584(int argument0) {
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
    // not written yet
}

void fn_800445EC() {
    fn_80044488(1, 65535);
}
}
