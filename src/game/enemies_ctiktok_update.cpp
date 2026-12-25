// Vexx (GJXP51) - TikTok: update
// Range: 0x801E10D0 - 0x801E11D0 (256 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80286398-0x802863A0, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

extern "C" {
// 0x801E10D0 (256 bytes)
void Update__7CTikTokFf(Creature* self, float time) {
    if (!fn_801CD7E8(self))
        return;
    if (Mode(self) != 5) {
        float speed = Mode(self) == 12 || Mode(self) == 8 || Mode(self) == 10 ? 1.0f : 0.0f;
        self->speedScale = speed;
        self->speedRate = speed;
        self->bodyScale = 0.0f;
    }
    MoveTowardsTarget__9CCreatureFf(self, time);
    self->V122(time);
    Update__9CCreatureFf(self, time);
}
}
