// Vexx (GJXP51) - Enemy that hides in the ground: end of the modes
// Range: 0x801C0F74 - 0x801C11B0 (572 bytes, 13 functions)
// Built with -mps-float.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C0F74 (172 bytes)
void AdvanceReappearMode__Q26Bosses12CNormalYabu2Ff(Burrower* self) {
    if (self->animationDone) {
        if (self->word1588)
            self->V76(27);
        else if (!HasMore(self->places))
            self->V76(28);
        else if (self->word1600)
            self->V76(20);
        else
            self->V76(29);
    }
}

// 0x801C1020 (4 bytes)
void ExitReappearMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C1024 (80 bytes)
void EnterThrowBigFireballMode__Q26Bosses12CNormalYabu2Fv(Burrower* self) {
    link__t8safe_ptr1Z6CActorP6CActor(&self->actor1576, 0);
    fn_801D3518(&self->target1368, Player(self));
}

// 0x801C1074 (72 bytes)
void AdvanceThrowBigFireballMode__Q26Bosses12CNormalYabu2Ff(Creature* self) {
    if (self->animationDone)
        self->V76(23);
}

// 0x801C10BC (4 bytes)
void ExitThrowBigFireballMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C10C0 (40 bytes)
void EnterSummonColumnMode__Q26Bosses12CNormalYabu2Fv(Burrower* self) {
    self->word1604 = 1;
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801C10E8 (96 bytes)
void AdvanceSummonColumnMode__Q26Bosses12CNormalYabu2Ff(Burrower* self) {
    if (self->animationDone)
        self->V76(1);
    else if (self->word1596)
        fn_801BC54C(self);
}

// 0x801C1148 (4 bytes)
void ExitSummonColumnMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C114C (4 bytes)
void EnterDeathReactionMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C1150 (4 bytes)
void AdvanceDeathReactionMode__Q26Bosses12CNormalYabu2Ff() {
}

// 0x801C1154 (4 bytes)
void ExitDeathReactionMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C1158 (44 bytes)
void fn_801C1158() {
    fn_801BCA50(1, 0xFFFF);
}

// 0x801C1184 (44 bytes)
void fn_801C1184() {
    fn_801BCA50(0, 0xFFFF);
}
}
