// Vexx (GJXP51) - Minion: preparation and update
// Range: 0x801DC458 - 0x801DC5F0 (408 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80285AF4-0x80285B00, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DC458 (44 bytes)
void fn_801DC458() {
    fn_801DB414(1, 65535);
}

// 0x801DC484 (144 bytes)
void Begin__13CShadowMinionFv(Minion* self) {
    AddCounters__6CActorFi(self, 1);
    Begin__9CCreatureFv(self);
    self->alertTime = 7.0f;
    int kind = WeaponKind(self);
    self->reach864 = kind == 5 ? 7.0f : kind == 3 ? 2.0f : 2.5f;
    DisableWeaponPlayerCollision__13CShadowMinionFv(self);
}

// 0x801DC514 (220 bytes)
void Update__13CShadowMinionFf(Minion* self, float time) {
    if (!fn_801CD7E8(self))
        return;
    MoveTowardsTarget__9CCreatureFf(self, time);
    self->V122(time);
    if (ModeNumber(self) != 20 && ModeNumber(self) != 19 && ModeNumber(self) != 21)
        self->V119();
    Update__9CCreatureFf(self, time);
}
}
