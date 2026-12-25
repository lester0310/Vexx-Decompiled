// Vexx (GJXP51) - Enemy that turns its head: update and modes
// Range: 0x801DE38C - 0x801DE720 (916 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x80285CE4-0x80285CF8, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
void HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(Creature*, Attacker*);
// 0x801DE38C (12 bytes)
const void* ModeTable__6CSharkCFv() {
    return m_ModeTable__6CShark;
}

// 0x801DE398 (12 bytes)
const void* ModeHierarchy__6CSharkCFv() {
    return m_ModeHierarchy__6CShark;
}

// 0x801DE3A4 (48 bytes)
void __dt__6CSharkFv(LookerTable* self, int) {
    self->table = __vt__6CShark;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}

// 0x801DE3D4 (148 bytes)
void Update__6CSharkFf(Creature* self, float time) {
    if (!Player(self))
        return;
    fn_800D6328(self, 13);
    PitchTowardsTarget__9CCreatureFf(self, time);
    MoveTowardsTarget__9CCreatureFf(self, time);
    self->V122(time);
    Update__9CCreatureFf(self, time);
}

// 0x801DE468 (104 bytes)
int ParseProperty__6CSharkFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__6CShark))
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801DE4D0 (100 bytes)
void HandleAllResourcesLoaded__6CSharkFP9CGeometry(Creature* self, int a) {
    HandleAllResourcesLoaded__9CCreatureFP9CGeometry(self, a);
    fn_800D62B8(self, 13, HeadTrackCallBack__6CSharkFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    self->V76(2);
}

// 0x801DE534 (76 bytes)
void HandleCollisionWithPlayer__6CSharkFR6CActorRC10CCollision(Creature* self, Attacker* attacker) {
    HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(self, attacker);
    self->V117(1.0f);
}

// 0x801DE580 (40 bytes)
void TurnOnCollisionWithPlayer__6CSharkFv(Creature* self) {
    self->collisionKinds |= 8;
    self->settings548 &= ~8;
    self->value928 = 0.0f;
}

// 0x801DE5A8 (32 bytes)
void TurnOffCollisionWithPlayer__6CSharkFf(Creature* self, float value) {
    self->value928 = value;
    self->collisionKinds &= ~8;
    self->settings548 |= 8;
}

// 0x801DE5C8 (200 bytes)
void EnterModeAfterCollisionWithPlayer__6CSharkFR6CActor(Creature* self) {
    if (self->ModeId() == 5) {
        self->value1308 = self->attackTime.Pick();
        self->V76(12);
    }
}

// 0x801DE690 (8 bytes)
int EnterRecoverOrNextBestMode__6CSharkFv() {
    return 0;
}

// 0x801DE698 (84 bytes)
void AdvanceRecoverMode__6CSharkFf(Creature* self) {
    self->bodyScale = 1.0f;
    if (self->countdown.expired)
        self->V76(2);
}

// 0x801DE6EC (52 bytes)
void AdvanceDieMode__6CSharkFf(Creature* self) {
    self->V55();
}
}
