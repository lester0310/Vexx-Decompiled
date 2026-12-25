// Vexx (GJXP51) - Angle between an enemy and the player; targets
// Range: 0x801D325C - 0x801D34C0 (612 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80284AF8-0x80284B00, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D325C (44 bytes)
void fn_801D325C() {
    fn_801D2A14(1, 0xFFFF);
}

// 0x801D3288 (392 bytes)
void ComputeAngleBetween__13CAngleBetweenCFv(PlayerAngle* self) {
    Vec3 way = Player(__rf__17safe_ptrCFv(&self->actor))->position;
    way -= __rf__17safe_ptrCFv(&self->actor)->Position();
    Vec3 forward = ForwardInWorld__6CActorCFv(__rf__17safe_ptrCFv(&self->actor));
    NormalizeFlat(way);
    NormalizeFlat(forward);
    self->angle = x_acos__Ff(Dot(way, forward));
}

// 0x801D3410 (76 bytes)
ActorTarget* __ct__Q210CGeneralAi7CTargetFv(ActorTarget* self) {
    __t8safe_ptr1Z6CActor(&self->actor);
    self->kind = 0;
    link__t8safe_ptr1Z6CActorP6CActor(&self->actor, 0);
    return self;
}

// 0x801D345C (100 bytes)
const Vec3& Position__Q210CGeneralAi7CTargetCFv(ActorTarget* self) {
    if (self->kind == 2)
        return self->point;
    if (self->kind == 1 && IsSet(self->actor))
        return __rf__17safe_ptrCFv(&self->actor)->position;
    return self->point;
}
}
