// Vexx (GJXP51) - Enemy that walks faster and faster to the player
// Range: 0x801D59EC - 0x801D5CC8 (732 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80284F18-0x80284F38 and .bss 0x8031EC14-0x8031EC1C, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
// 0x801D59EC (448 bytes)
int TargetIsWithinAttackRange__5CHulkCFf(Creature* self, float time) {
    static float minimumCosine = x_cos__Ff(0.7853982f);
    Vec3 way = Player(self)->position;
    way -= self->Position();
    Vec3 forward = ForwardInWorld__6CActorCFv(self);
    NormalizeFlat(way);
    NormalizeFlat(forward);
    if (Dot(forward, way) > minimumCosine)
        return TargetIsWithinAttackRange__9CCreatureCFf(self, time);
    return 0;
}

// 0x801D5BAC (284 bytes)
void AdvanceApproachMode__5CHulkFf(Brute* self) {
    Creature* player = Player(self);
    if (IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)) && player->InvulnerableTime() < 0.0001f) {
        self->V101();
        return;
    }
    if (self->walkSpeed < 1.25f)
        self->walkSpeed += 0.01f;
    sym_CActor_SetAnimationMultiplier(self, 1, self->walkSpeed);
    self->bodyScale = 1.0f;
    if (self->V144(1.0f))
        self->V76(5);
}
}
