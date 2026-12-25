// Vexx (GJXP51) - Jumping enemy: attack of a near player, functions that other enemies share
// Range: 0x801D11C0 - 0x801D1518 (856 bytes, 20 functions)
// Built with -mps-float. Owns .rodata 0x80284820-0x8028482C and .bss 0x8031EBCC-0x8031EBD4, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D11C0 (264 bytes)
void AdvanceHoldPositionMode__8CFlopperFf(Creature* self) {
    static float farthest = Square(5.0f);
    if (Player(self)->InvulnerableTime() < 0.0001f || ActorDistanceSquared(self, Player(self)) > farthest)
        self->V76(5);
}

// 0x801D12C8 (40 bytes)
void fn_801D12C8(int construct, int priority) {
    if (priority != 0xFFFF)
        return;
    if (construct == 0)
        return;
    lbl_8031EBD8 = 0;
}

// 0x801D12F0 (12 bytes)
const char* ModeTable__8CFlopperCFv() {
    return m_ModeTable__8CFlopper;
}

// 0x801D12FC (12 bytes)
const char* ModeHierarchy__8CFlopperCFv() {
    return m_ModeHierarchy__8CFlopper;
}

// 0x801D1308 (32 bytes)
void EnterDive__8CFlopperFR6CActor(FlyingEnemy* self) {
    EnterDiveMode__8CFlopperFv(self);
}

// 0x801D1328 (32 bytes)
void AdvanceDive__8CFlopperFR6CActorf(FlyingEnemy* self, float time) {
    AdvanceDiveMode__8CFlopperFf(self, time);
}

// 0x801D1348 (32 bytes)
void ExitDive__8CFlopperFR6CActor(Creature* self) {
    ExitDiveMode__8CFlopperFv(self);
}

// 0x801D1368 (32 bytes)
void EnterBump__8CFlopperFR6CActor(Creature* self) {
    EnterBumpMode__8CFlopperFv(self);
}

// 0x801D1388 (32 bytes)
void AdvanceBump__8CFlopperFR6CActorf(Creature* self) {
    AdvanceBumpMode__8CFlopperFf(self);
}

// 0x801D13A8 (32 bytes)
void ExitBump__8CFlopperFR6CActor(Creature* self) {
    ExitBumpMode__8CFlopperFv(self);
}

// 0x801D13C8 (32 bytes)
void EnterLookAround__8CFlopperFR6CActor(Creature* self) {
    EnterLookAroundMode__8CFlopperFv(self);
}

// 0x801D13E8 (32 bytes)
void AdvanceLookAround__8CFlopperFR6CActorf(Creature* self) {
    AdvanceLookAroundMode__8CFlopperFf(self);
}

// 0x801D1408 (32 bytes)
void ExitLookAround__8CFlopperFR6CActor(Creature* self) {
    ExitLookAroundMode__8CFlopperFv(self);
}

// 0x801D1428 (32 bytes)
void EnterJump__8CFlopperFR6CActor(Creature* self) {
    EnterJumpMode__8CFlopperFv(self);
}

// 0x801D1448 (32 bytes)
void AdvanceJump__8CFlopperFR6CActorf(Creature* self) {
    AdvanceJumpMode__8CFlopperFf(self);
}

// 0x801D1468 (32 bytes)
void ExitJump__8CFlopperFR6CActor(Creature* self) {
    ExitJumpMode__8CFlopperFv(self);
}

// 0x801D1488 (32 bytes)
void EnterHoldPosition__8CFlopperFR6CActor(Creature* self) {
    EnterHoldPositionMode__8CFlopperFv(self);
}

// 0x801D14A8 (32 bytes)
void AdvanceHoldPosition__8CFlopperFR6CActorf(Creature* self) {
    AdvanceHoldPositionMode__8CFlopperFf(self);
}

// 0x801D14C8 (32 bytes)
void ExitHoldPosition__8CFlopperFR6CActor(Creature* self) {
    ExitHoldPositionMode__8CFlopperFv(self);
}

// 0x801D14E8 (48 bytes)
void __dt__8CFlopperFv(CreatureTable* self) {
    self->table = __vt__8CFlopper;
    __dt__9CCreatureFv(self);
}
}
