// Vexx (GJXP51) - Whisper: aims beyond the player
// Range: 0x801E1C94 - 0x801E1D64 (208 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80286538-0x8028653C, so the constants must stay literals.
#include "game/creature_species.hpp"

// 0x801E1C94 (208 bytes)
void CWhisper::EnterAttackMode() {
    AimBeyondPlayer(this, 15.0f);
}
