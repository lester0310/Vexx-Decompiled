// Vexx (GJXP51) - Flink: creation, damage and modes; guard: recover mode
// Range: 0x801E3794 - 0x801E4174 (2528 bytes, 36 functions)
// Built with -mps-float. Owns .rodata 0x802867B8-0x802867F8, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
void HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(Creature*, Attacker*);
void HandleDamage__9CCreatureFR11CDamageInfoi(Creature*);     // INFERRED: takes more parameters; they pass through here

// 0x801E3794 (40 bytes)
void fn_801E3794(int initialize, unsigned short priority) {
    if (priority == 0xFFFF && initialize != 0)
        lbl_8031ECD8 = 0;
}

// 0x801E37BC (12 bytes)
const char* ModeTable__10CYabuGuardCFv() {
    return lbl_802866C8;
}

// 0x801E37C8 (12 bytes)
const char* ModeHierarchy__10CYabuGuardCFv() {
    return lbl_802866AC;
}

// 0x801E37D4 (32 bytes)
void fn_801E37D4(Flink* self) {
    EnterSwingAxeMode__10CYabuGuardFv(self);
}

// 0x801E37F4 (32 bytes)
void fn_801E37F4(Flink* self, float time) {
    AdvanceSwingAxeMode__10CYabuGuardFf(self, time);
}

// 0x801E3814 (32 bytes)
void fn_801E3814(Creature* self) {
    ExitSwingAxeMode__10CYabuGuardFv(self);
}

// 0x801E3834 (32 bytes)
void fn_801E3834(Creature* self) {
    EnterPullAxeMode__10CYabuGuardFv(self);
}

// 0x801E3854 (32 bytes)
void fn_801E3854(Creature* self) {
    AdvancePullAxeMode__10CYabuGuardFf(self);
}

// 0x801E3874 (32 bytes)
void fn_801E3874(Creature* self) {
    ExitPullAxeMode__10CYabuGuardFv(self);
}

// 0x801E3894 (48 bytes)
void __dt__10CYabuGuardFv(CreatureTable* self) {
    self->table = lbl_802CDC48;
    __dt__9CCreatureFv(self);
}

// 0x801E38C4 (120 bytes)
FlinkTable* Make__10CYabuGuardFPCcPCcPCc(int type, int name, int file) {
    FlinkTable* enemy = static_cast<FlinkTable*>(operator new(1416));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->table = lbl_802CDC48;
    enemy->modeElapsed = 0.0f;
    enemy->modeLimit = 0.0f;
    enemy->chance = 0.0f;
    enemy->fixedSpeeds = 1;
    return enemy;
}

// 0x801E393C (52 bytes)
void Setup__10CYabuGuardFv(Creature* self) {
    Setup__9CCreatureFv(self);
    self->byte109 = 0;
}

// 0x801E3970 (104 bytes)
int ParseProperty__10CYabuGuardFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80286738) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E39D8 (64 bytes)
int ChooseFlankAnimationOverlay__10CYabuGuardFv() {
    const int* values = lbl_802867F8;
    return values[x_rand2(0, 1)];
}

// 0x801E3A18 (68 bytes)
int ShouldIgnoreObstacleHandling__10CYabuGuardCFv(Creature* self) {
    return Mode(self) == 19 || Mode(self) == 20;
}

// 0x801E3A5C (44 bytes)
int IsAbleToLeaveStunModeToEnter__10CYabuGuardCFi(Creature* self, int mode) {
    int result = 0;
    if (mode == 6 || (mode == 16 && self->dying != 0))
        result = 1;
    return result;
}

// 0x801E3A88 (60 bytes)
void HandleDamage__10CYabuGuardFR11CDamageInfoi(Creature* self) {
    if (self->ModeId() != 6)
        HandleDamage__9CCreatureFR11CDamageInfoi(self);
}

// 0x801E3AC4 (108 bytes)
void DoAttack__10CYabuGuardFv(Flink* self) {
    float value = x_frand__Fff(0.0f, 1.0f);
    int mode = value <= self->chance ? 19 : 5;
    self->V76(mode);
}

// 0x801E3B30 (116 bytes)
void HandleCollisionWithPlayer__10CYabuGuardFR6CActorRC10CCollision(Creature* self, Attacker* player) {
    if (self->ModeId() != 6) {
        HandleCollisionWithPlayer__9CCreatureFR6CActorRC10CCollision(self, player);
    } else if (player->bounceKind == 2) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
    }
}

// 0x801E3BA4 (8 bytes)
int BounceAndDamagePlayerOnCollision__10CYabuGuardCFv() {
    return 0;
}

// 0x801E3BAC (8 bytes)
int MovesTowardsTargetDuringAttack__10CYabuGuardCFv() {
    return 0;
}

// 0x801E3BB4 (168 bytes)
void EnterRecoverOrNextBestMode__10CYabuGuardFv(Creature* self) {
    if (self->ModeId() == 8) {
        ChangeMode(self, 6);
    } else if (x_rand2(0, 99) > 69) {
        ChangeMode(self, 12);
    } else {
        self->value1308 = 0.5f;
        ChangeMode(self, 1);
    }
}

// 0x801E3C5C (56 bytes)
void EnterRetreatOrNextBestMode__10CYabuGuardFv(Creature* self) {
    self->V76(1);
}

// 0x801E3C94 (116 bytes)
void EnterSwingAxeMode__10CYabuGuardFv(Flink* self) {
    self->modeElapsed = 0.0f;
    self->bodyScale = 1.0f;
    self->target.kind = self->target1312.kind;
    __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(&self->target.actor, &self->target1312.actor);
    self->target.point = self->target1312.point;
}

// 0x801E3D08 (204 bytes)
void AdvanceSwingAxeMode__10CYabuGuardFf(Flink* self, float time) {
    void* target = TargetActor(self->target1312);
    self->bodyScale = 1.0f;
    if (!target) {
        self->scale908 = 1.0f;
        self->scale904 = 1.0f;
        self->V100();
    } else if (self->animationDone) {
        self->modeElapsed += time;
        if (self->modeElapsed >= self->modeLimit)
            self->V76(20);
    }
}

// 0x801E3DD4 (4 bytes)
void ExitSwingAxeMode__10CYabuGuardFv(Creature*) {
}

// 0x801E3DD8 (4 bytes)
void EnterPullAxeMode__10CYabuGuardFv(Creature*) {
}

// 0x801E3DDC (212 bytes)
void AdvancePullAxeMode__10CYabuGuardFf(Creature* self) {
    Creature* target = static_cast<Creature*>(TargetActor(self->target1312));
    self->bodyScale = 1.0f;
    if (!target) {
        self->V100();
    } else if (self->animationDone) {
        if (target->InvulnerableTime() > 0.0f)
            self->V108();
        else
            self->V103();
    }
}

// 0x801E3EB0 (4 bytes)
void ExitPullAxeMode__10CYabuGuardFv(Creature*) {
}

// 0x801E3EB4 (128 bytes)
void AdvanceEvadeMode__10CYabuGuardFf(Creature* self) {
    self->bodyScale = 1.0f;
    if (self->countdown.expired != 0) {
        if (Player(self)->ModeId() != 214)
            self->V103();
    }
}

// 0x801E3F34 (164 bytes)
void AdvanceFlankMode__10CYabuGuardFf(Creature* self) {
    if (self->animationDone) {
        if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)))
            self->V103();
        else
            self->V111();
    } else {
        fn_801D3518(&self->target1312, Player(self));
        FlankTarget__9CCreatureFv(self);
    }
}

// 0x801E3FD8 (56 bytes)
void EnterRecoverMode__10CYabuGuardFv(Creature* self) {
    EnterRecoverMode__9CCreatureFv(self);
    self->speed = 1.5f;
}

// 0x801E4010 (72 bytes)
void AdvanceRecoverMode__10CYabuGuardFf(Creature* self) {
    ActorTarget* target = &self->target1368;
    AdvanceRecoverMode__9CCreatureFf(self);
    fn_801D3518(target, Player(self));
}

// 0x801E4058 (68 bytes)
void sym_CYabuGuard_ExitRecoverMode(Creature* self) {
    self->bodyScale = 1.0f;
    sym_CCreature_ExitRecoverMode();
    self->speed = 1.0f;
}

// 0x801E409C (112 bytes)
void AdvanceIdleMode__10CYabuGuardFf(Creature* self, float time) {
    if (fn_801C7760(self) > 0.0f)
        fn_801D3518(&self->target1368, Player(self));
    AdvanceIdleMode__9CCreatureFf(self, time);
}

// 0x801E410C (104 bytes)
void AdvanceStunnedMode__10CYabuGuardFf(Creature* self) {
    const float shortest = 0.5f;
    if (self->ModeTime() > shortest)
        self->V76(6);
}
}
