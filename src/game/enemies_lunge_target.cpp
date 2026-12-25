// Vexx (GJXP51) - Lunging enemy: aims beyond the player
// Range: 0x801E1C94 - 0x801E1D64 (208 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80286538-0x8028653C, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
// 0x801E1C94 (208 bytes)
void EnterAttackMode__8CWhisperFv(Creature* self) {
    AimBeyondPlayer(self, 15.0f);
}
}
