// Vexx (GJXP51): game_controllers_front
// Range: 0x80044584 - 0x80044618 (148 bytes, 4 functions).
#pragma implementation "game_allocator_class.hpp"
#include "game/scene_level_management_decls.hpp"
#include "game/game_allocator_class.hpp"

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

}

// 0x800445DC (4 bytes)
void CGameAllocator::ShowStatistics() {}

extern "C" {

void InstallFirstChanceAllocator__14CGameAllocatorFv() {
    // INFERRED (approved exception, see AGENTS.md): retail reserves 32 bytes of the stack here and does nothing else. What stood here left no
    // instructions; the type is a guess. A port can drop it.
    char unused[32];
}

void _GLOBAL__I_GameAllocator_cpp() {
    __sinit_GameAllocator_cpp(1, 65535);
}
}
