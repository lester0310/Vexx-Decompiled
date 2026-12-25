// Vexx (GJXP51) - Enemy that hides in the ground: modes
// Range: 0x801C0B5C - 0x801C0E5C (768 bytes, 10 functions)
// Built with -mps-float. Owns .rodata 0x80282E10-0x80282E20, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C0B5C (4 bytes)
void fn_801C0B5C() {
}

// 0x801C0B60 (108 bytes)
int fn_801C0B60(Burrower* self) {
    int ready = 0;
    if (self->word1600) {
        bool done = false;
        if (empty__Q25x_std102list_Q25x_std27pair_17safe_ptr_6CActor__f__Q25x_std48allocator_Q25x_std27pair_17safe_ptr_6CActor__f___CFv(&self->followers) && self->followers.words[5] <= 0)
            done = true;
        if (done)
            ready = 1;
    }
    return ready;
}

// 0x801C0BCC (4 bytes)
void EnterMissingAmuletMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C0BD0 (72 bytes)
void AdvanceMissingAmuletMode__Q26Bosses12CNormalYabu2Ff(Creature* self) {
    if (self->animationDone)
        self->V76(1);
}

// 0x801C0C18 (4 bytes)
void ExitMissingAmuletMode__Q26Bosses12CNormalYabu2Fv() {
}

// 0x801C0C1C (72 bytes)
void AdvanceSummonWraithsMode__Q26Bosses12CNormalYabu2Ff(Creature* self) {
    if (self->animationDone)
        self->V76(29);
}

// 0x801C0C64 (72 bytes)
void AdvancePointMode__Q26Bosses12CNormalYabu2Ff(Creature* self) {
    if (self->animationDone)
        self->V76(23);
}

// 0x801C0CAC (160 bytes)
void AdvanceIdleMode__Q26Bosses12CNormalYabu2Ff(Burrower* self) {
    const float shortest = 2.0f;
    if (!self->word1588 && self->ModeTime() > shortest) {
        if (self->word1592)
            self->V76(21);
        else
            self->V76(28);
    }
}

// 0x801C0D4C (104 bytes)
void AdvanceScreamMode__Q26Bosses12CNormalYabu2Ff(Creature* self) {
    if (self->animationDone) {
        self->V238();
        self->V76(28);
    }
}

// 0x801C0DB4 (168 bytes)
void EnterDisappearMode__Q26Bosses12CNormalYabu2Fv(Burrower* self) {
    if (!self->word1600 && self->word1604) {
        PointerRange& places = self->places;
        if (HasMore(places)) {
            fn_80254F64(&places, self->placesEnd);
            self->placesEnd = places.words[2];
        }
    }
    self->collisionKinds &= ~2;
    fn_801D3518(&self->target1368, 0);
    if (self->hiddenTime < 0.0f)
        self->hiddenTime = 0.5f;
    self->lowered = 0;
}
}
