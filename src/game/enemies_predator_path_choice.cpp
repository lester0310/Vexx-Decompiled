// Vexx (GJXP51) - Predator: choice of the path
// Range: 0x801D9DF8 - 0x801DA23C (1092 bytes, 23 functions)
// Built with -mps-float. Owns .rodata 0x80285698-0x802856B0, so the constants must stay literals.
#include "game/enemies_predators.hpp"

extern "C" {
// 0x801D9DF8 (16 bytes)
void AdvanceRun__4CRexFR6CActorf(Creature* self) {
    self->bodyScale = 1.0f;
}

// 0x801D9E08 (4 bytes)
void ExitRun__4CRexFR6CActor() {
}

// 0x801D9E0C (4 bytes)
void EnterJump__4CRexFR6CActor() {
}

// 0x801D9E10 (72 bytes)
void AdvanceJump__4CRexFR6CActorf(Creature* self) {
    if (self->animationDone)
        self->V76(1);
}

// 0x801D9E58 (4 bytes)
void ExitJump__4CRexFR6CActor() {
}

// 0x801D9E5C (4 bytes)
void EnterBark__4CRexFR6CActor() {
}

// 0x801D9E60 (72 bytes)
void AdvanceBark__4CRexFR6CActorf(Creature* self) {
    if (self->animationDone)
        self->V76(1);
}

// 0x801D9EA8 (4 bytes)
void ExitBark__4CRexFR6CActor() {
}

// 0x801D9EAC (4 bytes)
void EnterGrowl__4CRexFR6CActor() {
}

// 0x801D9EB0 (72 bytes)
void AdvanceGrowl__4CRexFR6CActorf(Creature* self) {
    if (self->animationDone)
        self->V76(19);
}

// 0x801D9EF8 (4 bytes)
void ExitGrowl__4CRexFR6CActor() {
}

// 0x801D9EFC (12 bytes)
const char* ModeTable__4CRexCFv() {
    return m_ModeTable__4CRex;
}

// 0x801D9F08 (12 bytes)
const char* ModeHierarchy__4CRexCFv() {
    return m_ModeHierarchy__4CRex;
}

// 0x801D9F14 (80 bytes)
void __dt__4CRexFv(PredatorTable* self, int flags) {
    self->table = __vt__4CRex;
    __dt__16CInterestManagerFv(&self->chain, 2);
    fn_801CF850(self, flags);
}

// 0x801D9F64 (152 bytes)
void Setup__4CRexFv(Predator* self) {
    Setup__9CCreatureFv(self);
    Reach reach;
    reach.nearest = 90.0f;
    reach.farthest = 140.0f;
    self->byte943 = 0;
    Initialize__16CInterestManagerFP6CActori7vector2i(&self->chain, self, 1, reach, 1);
    self->nav = reinterpret_cast<NavLevel*>(self->level)->nav;
    self->value1192 = -1.0f;
    self->byte944 = 1;
    self->fixedSpeeds = 1;
}

// 0x801D9FFC (104 bytes)
int ParseProperty__4CRexFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__4CRex) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801DA064 (72 bytes)
void HandleAllResourcesLoaded__4CRexFP9CGeometry(Creature* self, int geometry) {
    HandleAllResourcesLoaded__9CCreatureFP9CGeometry(self, geometry);
    fn_800D62B8(self, 3, HeadTrackCallBack__4CRexFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
}

// 0x801DA0AC (168 bytes)
void HandleCollisionWithPlayer__4CRexFR6CActorRC10CCollision(Predator* self, Creature* other, int kind) {
    if ((ModeNumber(other) == 30 || PreviousMode(other) == 30) && self->waiting) {
        self->V76(8);
        self->waiting = 0;
    }
    takeHit(self, other, kind);
}

// 0x801DA154 (168 bytes)
// A hit does no damage; one on a certain part of the body makes it flinch.
void HandleDamage__4CRexFR11CDamageInfoi(Creature* self, Hit* hit, int kind) {
    if (hit->part && hit->part->bone >= 0) {
        if (!x_strcmp__FPCcT0(HEAD_COLLISION_SPHERE__17_unnamed_Rex_cpp_, (*reinterpret_cast<BodyParts*>(self)->bones)[hit->part->bone]->name))
            self->V76(8);
    }
    hit->damage = 0.0f;
    takeDamage(self, hit, kind);
}

// 0x801DA1FC (4 bytes)
void HandleBeingHurt__4CRexFv() {
}

// 0x801DA200 (48 bytes)
void HandleAttackFromPlayer__4CRexFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int kind, int value, float* damage) {
    *damage = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, kind, value, damage);
}

// 0x801DA230 (4 bytes)
void fn_801DA230() {
}

// 0x801DA234 (8 bytes)
int fn_801DA234() {
    return 0;
}
}
