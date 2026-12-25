// Vexx (GJXP51) - World creatures: movement on a path
// Range: 0x801D774C - 0x801D80F0 (2468 bytes, 18 functions)
// Built with -mps-float. Owns .rodata 0x802853A0-0x802853D0 and .bss 0x8031EC34-0x8031EC4C, so the constants must stay literals.
#include "game/enemies_predators.hpp"

extern "C" {
// 0x801D774C (544 bytes)
void AdvanceAttackMode__7CPuggleFf(Creature* self, float time) {
    if (FlatDistanceSquared(self, Player(self)) < Square(1.5f)) {
        static float minimumCosine = x_cos__Ff(0.2617994f);
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = Player(self)->position;
        way -= self->Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) {
            self->V76(19);
            return;
        }
    }
    AdvanceAttackMode__9CCreatureFf(self, time);
}

// 0x801D796C (236 bytes)
// Aims beyond the player.
void EnterChargeMode__7CPuggleFv(Creature* self) {
    const float beyond = 1.5f;
    Vec3 way = Player(self)->Position() - self->Position();
    Vec3 point(way.x * beyond + Player(self)->position.x, Player(self)->Position().y, way.z * beyond + Player(self)->position.z);
    AimAt(self, point);
}

// 0x801D7A58 (576 bytes)
void AdvanceChargeMode__7CPuggleFf(Creature* self) {
    if (!IsAttackable(Player(self))) {
        self->V76(1);
        return;
    }
    const float longest = 5.0f;
    if (HasReachedMoveTarget__10CGeneralAiCFf(self, lbl_802831A4) || self->ModeTime() > longest) {
        static float minimumCosine = x_cos__Ff(0.87266463f);
        Vec3 forward = ForwardInWorld__6CActorCFv(self);
        Vec3 way = Player(self)->position;
        way -= self->Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) < minimumCosine)
            self->V76(20);
    }
}

// 0x801D7C98 (452 bytes)
void AdvanceMissedMode__7CPuggleFf(Creature* self) {
    static float minimumCosine = x_cos__Ff(0.2617994f);
    Vec3 forward = ForwardInWorld__6CActorCFv(self);
    Vec3 way = Player(self)->position;
    way -= self->Position();
    NormalizeFlat(forward);
    NormalizeFlat(way);
    if (Dot(forward, way) > minimumCosine)
        self->V76(2);
}

// 0x801D7E5C (12 bytes)
const char* ModeTable__7CPuggleCFv() {
    return m_ModeTable__7CPuggle;
}

// 0x801D7E68 (12 bytes)
const char* ModeHierarchy__7CPuggleCFv() {
    return m_ModeHierarchy__7CPuggle;
}

// 0x801D7E74 (32 bytes)
void EnterMissed__7CPuggleFR6CActor(Creature* self) {
    EnterMissedMode__7CPuggleFv(self);
}

// 0x801D7E94 (32 bytes)
void AdvanceMissed__7CPuggleFR6CActorf(Creature* self) {
    AdvanceMissedMode__7CPuggleFf(self);
}

// 0x801D7EB4 (4 bytes)
void ExitMissed__7CPuggleFR6CActor() {
}

// 0x801D7EB8 (32 bytes)
void EnterCharge__7CPuggleFR6CActor(Creature* self) {
    EnterChargeMode__7CPuggleFv(self);
}

// 0x801D7ED8 (32 bytes)
void AdvanceCharge__7CPuggleFR6CActorf(Creature* self) {
    AdvanceChargeMode__7CPuggleFf(self);
}

// 0x801D7EF8 (4 bytes)
void ExitCharge__7CPuggleFR6CActor() {
}

// 0x801D7EFC (48 bytes)
void __dt__7CPuggleFv(CreatureTable* self) {
    self->table = __vt__7CPuggle;
    __dt__9CCreatureFv(self);
}

// 0x801D7F2C (116 bytes)
void Update__7CPuggleFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D7FA0 (104 bytes)
int ParseProperty__7CPuggleFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__7CPuggle) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D8008 (68 bytes)
int BounceAndDamagePlayerOnCollision__7CPuggleCFv(Creature* self) {
    return ModeNumber(self) == 19 || ModeNumber(self) == 5;
}

// 0x801D804C (92 bytes)
CreatureTable* Make__7CPuggleFPCcPCcPCc(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1400));
    fn_801C3840(enemy, type, name, file);
    enemy->table = __vt__7CPuggle;
    return enemy;
}

// 0x801D80A8 (72 bytes)
void EnterMissedMode__7CPuggleFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    fn_801D3518(&self->target1368, Player(self));
}
}
