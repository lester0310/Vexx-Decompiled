// Vexx (GJXP51) - CPlayerClimb: sticks on a bar
// Range: 0x801EE1A0 - 0x801EE2D0 (304 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80287868-0x80287870, so the constants must stay literals.
#include "game/enemies_mascot.hpp"
#include "game/player_climb.hpp"

extern "C" {
// 0x801EE1A0 (304 bytes)
void SetMonkeyBarClimbingMode__12CPlayerClimbFv(CPlayerClimb* self) {
    PlayerMode mode = self->player->CurrentMode();
    if (mode == kMonkeyBarMove) {
        if (distance(self->player->stickY) < 0.5f && distance(self->player->stickX) < 0.5f) {
            mode = kMonkeyBarIdleRight;
            if (self->player->movingHand == 0)
                mode = kMonkeyBarIdleLeft;
        }
    } else if (distance(self->player->stickY) > 0.5f || distance(self->player->stickX) > 0.5f) {
        if (mode == kMonkeyBarIdleRight)
            self->barHand = 0;
        else
            self->barHand = 1;
        mode = kMonkeyBarMove;
    }
    self->player->ChangeMode(mode);
}
}
