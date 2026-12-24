// Vexx (GJXP51) - Wall climber: attachment to a wall
// Range: 0x801E94B4 - 0x801E9718 (612 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80287594-0x802875AC, so the constants must stay literals.
#include "game/countdown_display.hpp"

extern "C" {
// 0x801E94B4 (472 bytes)
CWallClimber* fn_801E94B4(CWallClimber* self, const CLevel* level, float radius, float a, float b, float forward, float backward, int mask, int materialKinds, int faceKinds) {
    self->level = level;
    __t8safe_ptr1Z6CActor(&self->actor);
    self->radius = radius;
    self->isActive = 0;
    self->mask = mask;
    self->materialKinds = materialKinds;
    self->faceKinds = faceKinds;
    self->value24 = Loosen(a);
    self->value28 = Loosen(b);
    self->forwardLimit = Loosen(forward);
    self->backwardLimit = Loosen(backward);
    return self;
}

// 0x801E968C (96 bytes)
int fn_801E968C(CWallClimber* self, const CCollision& hit) {
    self->isActive = 0;
    if (fn_801E87E0(self, hit, 0, 0) != 0) {
        self->isActive = 1;
        sym_CWallClimber_SetCollision(self, hit);
    }
    return self->isActive;
}

// 0x801E96EC (44 bytes)
void fn_801E96EC() {
    fn_801E92B8(1, 65535);
}
}
