// Vexx (GJXP51) - Creatures: start of a mode
// Range: 0x801C63F4 - 0x801C6828 (1076 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x8028393C-0x80283944, so the constants must stay literals.
#include "game/enemies_tiktok.hpp"

extern "C" {
// 0x801C63F4 (196 bytes)
int EnterTauntOrNextBestMode__9CCreatureFv(CreatureCore* self) {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = self->V126();
    else if (self->ModeId() != 13) {
        if (self->state1000 && !self->word828)
            result = self->V138();
        else
            result = self->V103();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C64B8 (200 bytes)
int EnterRecoverOrNextBestMode__9CCreatureFv(CreatureCore* self) {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = self->V126();
    else if (self->ModeId() != 12) {
        if (self->state800)
            result = self->V137();
        else
            self->V103();
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C6580 (400 bytes)
int EnterRetreatOrNextBestMode__9CCreatureFv(CreatureCore* self) {
    int result = 0;
    if (++ModeSelectionRecursion > 5)
        result = self->V126();
    else if (self->ModeId() != 14) {
        if (self->state2000) {
            self->value1308 = self->attackTime.Pick();
            result = self->V139();
        } else {
            self->value1308 = self->attackTime.Pick();
            result = self->V111();
        }
    }
    ModeSelectionRecursion--;
    return result;
}

// 0x801C6710 (280 bytes)
int EnterReturnOrNextBestMode__9CCreatureFv(CreatureCore* self) {
    int result = 0;
    ModeSelectionRecursion++;
    ActorBase* enemy = TargetActor(self->target1312);
    if (ModeSelectionRecursion > 5)
        result = self->V126();
    else if (enemy && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, enemy))
        self->V103();
    else if (self->ModeId() != 15) {
        if (self->state4000)
            result = self->V140();
        else
            result = self->V100();
    }
    ModeSelectionRecursion--;
    return result;
}
}
