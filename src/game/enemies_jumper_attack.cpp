// Vexx (GJXP51) - Jumping enemy: attack of a near player, functions that other enemies share
// Range: 0x801D11C0 - 0x801D1518 (856 bytes, 20 functions)
// Built with -mps-float. Owns .rodata 0x80284820-0x8028482C and .bss 0x8031EBCC-0x8031EBD4, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D11C0 (264 bytes)
void fn_801D11C0(Creature* self) {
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
    return lbl_802846F8;
}

// 0x801D12FC (12 bytes)
const char* ModeHierarchy__8CFlopperCFv() {
    return lbl_802846BC;
}

// 0x801D1308 (32 bytes)
void fn_801D1308(FlyingEnemy* self) {
    EnterDiveMode__8CFlopperFv(self);
}

// 0x801D1328 (32 bytes)
void fn_801D1328(FlyingEnemy* self, float time) {
    fn_801D0D08(self, time);
}

// 0x801D1348 (32 bytes)
void fn_801D1348(Creature* self) {
    fn_801D0F24(self);
}

// 0x801D1368 (32 bytes)
void fn_801D1368(Creature* self) {
    fn_801D1884(self);
}

// 0x801D1388 (32 bytes)
void fn_801D1388(Creature* self) {
    fn_801D18EC(self);
}

// 0x801D13A8 (32 bytes)
void fn_801D13A8(Creature* self) {
    fn_801D1934(self);
}

// 0x801D13C8 (32 bytes)
void fn_801D13C8(Creature* self) {
    fn_801D1948(self);
}

// 0x801D13E8 (32 bytes)
void fn_801D13E8(Creature* self) {
    fn_801D1988(self);
}

// 0x801D1408 (32 bytes)
void fn_801D1408(Creature* self) {
    fn_801D19D0(self);
}

// 0x801D1428 (32 bytes)
void fn_801D1428(Creature* self) {
    fn_801D1A10(self);
}

// 0x801D1448 (32 bytes)
void fn_801D1448(Creature* self) {
    fn_801D1068(self);
}

// 0x801D1468 (32 bytes)
void fn_801D1468(Creature* self) {
    fn_801D1A1C(self);
}

// 0x801D1488 (32 bytes)
void fn_801D1488(Creature* self) {
    fn_801D1A78(self);
}

// 0x801D14A8 (32 bytes)
void fn_801D14A8(Creature* self) {
    fn_801D11C0(self);
}

// 0x801D14C8 (32 bytes)
void fn_801D14C8(Creature* self) {
    fn_801D1A98(self);
}

// 0x801D14E8 (48 bytes)
void __dt__8CFlopperFv(CreatureTable* self) {
    self->table = lbl_802C3C28;
    __dt__9CCreatureFv(self);
}
}
