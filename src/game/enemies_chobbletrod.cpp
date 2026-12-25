// Vexx (GJXP51) - Hobbletrod: approach mode
// Range: 0x801D58DC - 0x801D59EC (272 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80284E64-0x80284E6C, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" void fn_801D5494(int initialize, unsigned short priority);

// 0x801D58DC (72 bytes)
void CHobbleTrod::EnterApproachMode() {
    SetTargets(Player(this));
    unknown1416 = 0;
}

// 0x801D5924 (156 bytes)
void CHobbleTrod::ExitStunFarMode() {
    CCreature::ExitStunFarMode();
    m_ignorePlayerTimeLeft = m_ignorePlayerTime.Pick();
    unknown1420 = 1;
}

// 0x801D59C0 (44 bytes)
extern "C" void fn_801D59C0() {
    fn_801D5494(1, 0xFFFF);
}
