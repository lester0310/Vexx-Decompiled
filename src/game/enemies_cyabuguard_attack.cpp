// Vexx (GJXP51) - Guard: reacts to attacks and attacks the player
// Range: 0x801E3350 - 0x801E3794 (1092 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80286768-0x8028678C and .bss 0x8031ECCC-0x8031ECD4, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
// 0x801E3350 (396 bytes)
void DetectPlayerAttack__10CYabuGuardFv(Creature* self) {
    Creature* player = Player(self);
    if (AttackKind(player) && Mode(self) != 5 && Mode(self) != 20 && Mode(self) != 7 && Mode(self) != 11) {
        const float reachSquared = Square(4.0f);
        int number = AttackNumber(player);
        if (number != self->seenAttack && (self->targetKinds == 0 || (KindBit(AttackKind(player)) & self->targetKinds))
            && flatDistanceSquared(self->position, player->position) <= reachSquared
            && distance(fn_800D5650(self, player)) <= 1.3962634f) {
            self->seenAttack = number;
            SetTargets__10CGeneralAiFP6CActor(self, player);
            self->V76(0);
            self->V76(6);
        }
    }
}

// 0x801E34DC (448 bytes)
int TargetIsWithinAttackRange__10CYabuGuardCFf(Creature* self, float time) {
    static float minimumCosine = x_cos__Ff(0.5235988f);
    Vec3 toPlayer = Player(self)->position;
    toPlayer -= self->Position();
    Vec3 forward = ForwardInWorld__6CActorCFv(self);
    NormalizeFlat(toPlayer);
    NormalizeFlat(forward);
    if (Dot(forward, toPlayer) > minimumCosine)
        return TargetIsWithinAttackRange__9CCreatureCFf(self, time);
    return 0;
}

// 0x801E369C (248 bytes)
void EnterEvadeMode__10CYabuGuardFv(Creature* self) {
    Creature* player = Player(self);
    self->StartCountdown(self->range712.Pick());
    fn_801D3518(&self->target1312, player);
    fn_801D3518(&self->target1368, player);
    fn_801D3518(&self->target, 0);
    self->bodyScale = 1.0f;
}
}
