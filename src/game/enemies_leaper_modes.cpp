// Vexx (GJXP51) - Leaping enemy: leap at the player
// Range: 0x801C27C8 - 0x801C2D94 (1484 bytes, 18 functions)
// Built with -mps-float. Owns .rodata 0x802830AC-0x802830C4 and .bss 0x8031EB9C-0x8031EBA4, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C27C8 (44 bytes)
void fn_801C27C8() {
    fn_801C204C(1, 0xFFFF);
}

// 0x801C27F4 (272 bytes)
void HandleAttackFromPlayer__14CBoulderDasherFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int a, int kind, float* value) {
    bool jumping = ModeNumber(self) == 21 || ModeNumber(self) == 8;
    if (!jumping || kind != 8) {
        *value = 0.0f;
        if (ModeNumber(self) == 2 || ModeNumber(self) == 15 || ModeNumber(self) == 1)
            self->V76(4);
    }
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, a, kind, value);
}

// 0x801C2904 (204 bytes)
void AdvanceApproachMode__14CBoulderDasherFf(Creature* self) {
    static float nearest = Square(self->reach864);
    if (ActorDistanceSquared(self, Player(self)) < nearest)
        self->V76(19);
}

// 0x801C29D0 (336 bytes)
void EnterAttackMode__14CBoulderDasherFv(Creature* self) {
    EnterAttackMode__9CCreatureFv(self);
    const Vec3& to = Player(self)->Position();
    ResetTargets__10CGeneralAiFv(self);
    Set__Q210CGeneralAi7CTargetFRC7vector3(&self->target1368, to);
    self->speed = 4.0f;
    self->byte943 = 0;
    float gravity = -Gravity(self) * self->level->gravity;
    Vec3 way(to.x, self->Position().y, to.z);
    way -= self->Position();
    Vec3 velocity;
    FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&velocity, way, 0.5f, self->animation->attackHeight, gravity);
    SetVelocity(self, velocity);
    self->settings548 |= 0x20;
    self->collisionKinds &= ~8;
    self->collisionMask |= 8;
}

// 0x801C2B20 (232 bytes)
void AdvanceAttackMode__14CBoulderDasherFf(Creature* self) {
    fn_801D3518(&self->target, 0);
    if (self->ModeTime() > 0.1f && LastContact(self) && LastContact(self)->touching
        && __opP6CActor__Ct8safe_ptr1Z6CActor(&LastContact(self)->actor) != Player(self))
        self->V76(20);
}

// 0x801C2C08 (12 bytes)
const char* ModeTable__14CBoulderDasherCFv() {
    return m_ModeTable__14CBoulderDasher;
}

// 0x801C2C14 (12 bytes)
const char* ModeHierarchy__14CBoulderDasherCFv() {
    return m_ModeHierarchy__14CBoulderDasher;
}

// 0x801C2C20 (32 bytes)
void EnterPrepareToJump__14CBoulderDasherFR6CActor(Creature* self) {
    EnterPrepareToJumpMode__14CBoulderDasherFv(self);
}

// 0x801C2C40 (32 bytes)
void AdvancePrepareToJump__14CBoulderDasherFR6CActorf(Creature* self) {
    AdvancePrepareToJumpMode__14CBoulderDasherFf(self);
}

// 0x801C2C60 (32 bytes)
void ExitPrepareToJump__14CBoulderDasherFR6CActor() {
    ExitPrepareToJumpMode__14CBoulderDasherFv();
}

// 0x801C2C80 (32 bytes)
void EnterHitGround__14CBoulderDasherFR6CActor() {
    EnterHitGroundMode__14CBoulderDasherFv();
}

// 0x801C2CA0 (32 bytes)
void AdvanceHitGround__14CBoulderDasherFR6CActorf(Creature* self) {
    AdvanceHitGroundMode__14CBoulderDasherFf(self);
}

// 0x801C2CC0 (32 bytes)
void ExitHitGround__14CBoulderDasherFR6CActor(Creature* self) {
    ExitHitGroundMode__14CBoulderDasherFv(self);
}

// 0x801C2CE0 (4 bytes)
void EnterUncurl__14CBoulderDasherFR6CActor() {
}

// 0x801C2CE4 (32 bytes)
void AdvanceUncurl__14CBoulderDasherFR6CActorf(Creature* self) {
    AdvanceUncurlMode__14CBoulderDasherFf(self);
}

// 0x801C2D04 (4 bytes)
void ExitUncurl__14CBoulderDasherFR6CActor() {
}

// 0x801C2D08 (48 bytes)
void __dt__14CBoulderDasherFv(CreatureTable* self) {
    self->table = __vt__14CBoulderDasher;
    __dt__9CCreatureFv(self);
}

// 0x801C2D38 (92 bytes)
JumperTable* Make__14CBoulderDasherFPCcPCcPCc(int type, int name, int file) {
    JumperTable* self = static_cast<JumperTable*>(operator new(1400));
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__14CBoulderDasher;
    return self;
}
}
