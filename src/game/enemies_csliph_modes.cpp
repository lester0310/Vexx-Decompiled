// Vexx (GJXP51) - Sliph modes: hides for a random time, then attacks
// Range: 0x801E0134 - 0x801E0A08 (2260 bytes, 41 functions)
// Built with -mps-float. Owns .rodata 0x802860B0-0x802860F8, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

struct RandomTimer {
    float base, spread;
    float limit;                    // 8
    float elapsed;                  // 12
    void Start() {
        limit = base + x_frand__Fff(-spread, spread);
        limit = maxFloat(limit, 0.0f);
        elapsed = 0.0f;
    }
    bool Advance(float time) {
        elapsed += time;
        return elapsed > limit;
    }
};

struct Sliph : Creature {
    char pad1400[80];
    Vec3 attackPoint;               // 1480
    char pad1492[12];
    RandomTimer hidden;             // 1504
};

inline void* TargetActor(const ActorTarget& target) {
    return target.kind == 1 ? __cl__Ct8safe_ptr1Z6CActor(&target.actor) : 0;
}

extern "C" {
// 0x801E0134 (128 bytes)
void sym_CSliph_EnterAttackMode(Sliph* self) {
    ActorTarget* target = &self->target1312;
    EnterAttackMode__9CCreatureFv(self);
    fn_801D3518(target, Player__6CLevelCFi(self->level, 0));
    self->attackPoint = Player__6CLevelCFi(self->level, 0)->position;
    self->collisionMask |= 0x20;
}

// 0x801E01B4 (144 bytes)
void EnterHideMode__6CSliphFv(Sliph* self) {
    SetRendered__6CActorFi(self, 0);
    self->settings548 |= 8;
    ResetTargets__10CGeneralAiFv(self);
    self->hidden.Start();
}

// 0x801E0244 (192 bytes)
void AdvanceHideMode__6CSliphFf(Sliph* self, float time) {
    if (self->hidden.Advance(time))
        self->V76(20);
    void* target = TargetActor(self->target1312);
    if (target != 0 && !IgnoreThisTarget__9CCreatureCFRC6CActor(self, target))
        self->V76(22);
}

// 0x801E0304 (128 bytes)
void ExitHideMode__6CSliphFv(Sliph* self) {
    self->hidden.Start();
    self->settings548 &= ~8;
}

// 0x801E0384 (4 bytes)
void EnterPeekMode__6CSliphFv() {}

// 0x801E0388 (88 bytes)
void AdvancePeekMode__6CSliphFf(Creature* self) {
    SetRendered__6CActorFi(self, 1);
    if (self->animationDone)
        self->V76(21);
}

// 0x801E03E0 (4 bytes)
void ExitPeekMode__6CSliphFv() {}

// 0x801E03E4 (4 bytes)
void EnterEnterHoleMode__6CSliphFv() {}

// 0x801E03E8 (72 bytes)
void AdvanceEnterHoleMode__6CSliphFf(Creature* self) {
    if (self->animationDone)
        self->V76(19);
}

// 0x801E0430 (4 bytes)
void ExitEnterHoleMode__6CSliphFv() {}

// 0x801E0434 (4 bytes)
void EnterExitHoleMode__6CSliphFv() {}

// 0x801E0438 (88 bytes)
void AdvanceExitHoleMode__6CSliphFf(Creature* self) {
    SetRendered__6CActorFi(self, 1);
    if (self->animationDone)
        self->V76(1);
}

// 0x801E0490 (4 bytes)
void ExitExitHoleMode__6CSliphFv() {}

// 0x801E0494 (96 bytes)
int DoIdle__6CSliphFv(Creature* self) {
    int changed;
    if (self->ModeId() == 22)
        changed = 0;
    else
        changed = self->V76(1);
    return changed;
}

// 0x801E04F4 (72 bytes)
void AdvanceRecoverMode__6CSliphFf(Creature* self) {
    if (self->animationDone)
        self->V76(1);
}

// 0x801E053C (4 bytes)
void fn_801E053C() {}

// 0x801E0540 (104 bytes)
void fn_801E0540(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E05A8 (4 bytes)
void fn_801E05A8() {}

// 0x801E05AC (4 bytes)
void fn_801E05AC() {}

// 0x801E05B0 (104 bytes)
void fn_801E05B0(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E0618 (4 bytes)
void fn_801E0618() {}

// 0x801E061C (4 bytes)
void fn_801E061C() {}

// 0x801E0620 (104 bytes)
void fn_801E0620(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E0688 (4 bytes)
void fn_801E0688() {}

// 0x801E068C (4 bytes)
void fn_801E068C() {}

// 0x801E0690 (104 bytes)
void fn_801E0690(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E06F8 (4 bytes)
void fn_801E06F8() {}

// 0x801E06FC (4 bytes)
void fn_801E06FC() {}

// 0x801E0700 (104 bytes)
void fn_801E0700(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E0768 (4 bytes)
void fn_801E0768() {}

// 0x801E076C (4 bytes)
void fn_801E076C() {}

// 0x801E0770 (104 bytes)
void fn_801E0770(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E07D8 (4 bytes)
void fn_801E07D8() {}

// 0x801E07DC (4 bytes)
void fn_801E07DC() {}

// 0x801E07E0 (104 bytes)
void fn_801E07E0(Creature* self) {
    if (self->ModeTime() > 0.5f)
        self->V76(12);
}

// 0x801E0848 (4 bytes)
void fn_801E0848() {}

// 0x801E084C (4 bytes)
void fn_801E084C() {}

// 0x801E0850 (196 bytes)
void fn_801E0850(Creature* self) {
    self->scale908 = 0.0f;
    if (self->animationDone) {
        self->V76(21);
        self->value1308 = self->attackTime.Pick();
    }
}

// 0x801E0914 (4 bytes)
void fn_801E0914() {}

// 0x801E0918 (44 bytes)
void fn_801E0918() {
    fn_801DF92C(1, 0xFFFF);
}

// 0x801E0944 (196 bytes)
void fn_801E0944(Creature* self, float time) {
    if (!fn_801CD7E8(self))
        return;
    if (Mode(self) != 16) {
        if (Mode(self) != 19 && Mode(self) != 20)
            MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
    }
    Update__9CCreatureFf(self, time);
}
}
