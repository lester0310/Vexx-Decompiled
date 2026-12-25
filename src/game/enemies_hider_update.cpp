// Vexx (GJXP51) - Enemy that hides: update
// Range: 0x801DE720 - 0x801DE9A4 (644 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80285F84-0x80285F94, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DE720 (644 bytes)
void Update__6CSliphFf(Hider* self, float time) {
    if (!fn_801CD7E8(self))
        return;
    self->V118();
    fn_800D6328(self, 12);
    if (ModeNumber(self) == 5 || ModeNumber(self) == 23 || ModeNumber(self) == 24 || ModeNumber(self) == 25
        || ModeNumber(self) == 26 || ModeNumber(self) == 27 || ModeNumber(self) == 28 || ModeNumber(self) == 29) {
        fn_800D6328(self, 5);
        if (self->ModeTime() > 0.1f && Player(self)->InvulnerableTime() < 0.0001f && SquaredDistance(self->headPosition, Player(self)->Position()) < Square(2.0f)) {
            self->V13(6, self, const_cast<char*>(ATTACH_PLAYER_CAUSE_NAME_967));
            self->settings548 |= 8;
            self->V76(30);
        }
    } else {
        fn_800D62F0(self, 5);
        fn_801D3518(&self->target1368, Player(self));
        self->V122(time);
    }
    Update__9CCreatureFf(self, time);
}
}
