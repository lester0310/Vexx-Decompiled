// Vexx (GJXP51) - Rex: creation and modes
// Range: 0x801DB414 - 0x801DB7AC (920 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x80285924-0x8028593C, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
// 0x801DB414 (80 bytes)
void fn_801DB414(int construct, int priority) {
    if (priority == 0xFFFF && construct != 0) {
        lbl_8031EC88 = 0;
        HIDE_DISTANCE_SQRD__25_unnamed_ShadowCreep_cpp_ = Square(5.0f);
        REAPPEAR_DISTANCE_SQRD__25_unnamed_ShadowCreep_cpp_ = Square(6.0f);
    }
}

// 0x801DB464 (12 bytes)
const char* ModeTable__17CBaseShadowWraithCFv() {
    return m_ModeTable__17CBaseShadowWraith;
}

// 0x801DB470 (12 bytes)
const char* ModeHierarchy__17CBaseShadowWraithCFv() {
    return m_ModeHierarchy__17CBaseShadowWraith;
}

// 0x801DB47C (132 bytes)
RexTable* __ct__17CBaseShadowWraithFPCcPCcPCc(RexTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__17CBaseShadowWraith;
    self->lastVelocity.Set(0.0f, 0.0f, 0.0f);
    self->velocity.Set(0.0f, 0.0f, 0.0f);
    self->prey = 0;
    self->climbs = 1;
    self->value1192 = -1.0f;
    SetFlag(self->byte944, 1);
    return self;
}

// 0x801DB500 (48 bytes)
void __dt__17CBaseShadowWraithFv(CreatureTable* self) {
    self->table = __vt__17CBaseShadowWraith;
    __dt__9CCreatureFv(self);
}

// 0x801DB530 (132 bytes)
void Update__17CBaseShadowWraithFf(Creature* self, float time) {
    if (HasTurnSetting(self))
        MoveTowardsTarget__9CCreatureFf(self, time);
    self->V122(time);
    Update__9CCreatureFf(self, time);
}

// 0x801DB5B4 (104 bytes)
int ParseProperty__17CBaseShadowWraithFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285750) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801DB61C (144 bytes)
void HandleCollisionWithPlayer__17CBaseShadowWraithFR6CActorRC10CCollision(Creature* self, Attacker* attacker) {
    if (reinterpret_cast<Attacker*>(Player(self))->bounceKind == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    } else if (self->ModeId() == 5) {
        BounceAndDamage__9CCreatureFR6CActor(self, attacker);
    }
}

// 0x801DB6AC (4 bytes)
void TargetPlayer__17CBaseShadowWraithFP6CActor() {
}

// 0x801DB6B0 (8 bytes)
int EnterAttackOrNextBestMode__17CBaseShadowWraithFv() {
    return 0;
}

// 0x801DB6B8 (220 bytes)
void ExitAttackMode__17CBaseShadowWraithFv(Creature* self) {
    ChangeAngles(self).x = 0.0f;
    if (!self->physics)
        AddPhysics__6CActorFv(self);
    self->physics->velocity.Zero();
    self->byte943 = 1;
    UseGroundInfo__6CActorFi(self, 0);
    self->collisionMask &= ~0x103;
    self->collisionKinds |= 0x103;
}

// 0x801DB794 (12 bytes)
const char* ModeTable__13CShadowWraithCFv() {
    return m_ModeTable__13CShadowWraith;
}

// 0x801DB7A0 (12 bytes)
const char* ModeHierarchy__13CShadowWraithCFv() {
    return m_ModeHierarchy__13CShadowWraith;
}
}
