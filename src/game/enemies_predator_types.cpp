// Vexx (GJXP51) - World creatures: update, names and properties
// Range: 0x801D6F94 - 0x801D763C (1704 bytes, 20 functions)
// Built with -mps-float. Owns .rodata 0x8028525C-0x80285270, so the constants must stay literals.
#include "game/enemies_predators.hpp"

extern "C" {
// 0x801D6F94 (104 bytes)
int fn_801D6F94(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285144) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D6FFC (4 bytes)
void fn_801D6FFC() {
}

// 0x801D7000 (8 bytes)
int fn_801D7000() {
    return 0;
}

// 0x801D7008 (92 bytes)
CreatureTable* Make__7CModdaxFPCcPCcPCc(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1400));
    fn_801C3840(enemy, type, name, file);
    enemy->table = lbl_802C7810;
    return enemy;
}

// 0x801D7064 (268 bytes)
// Attacks only a target that it looks at.
int TargetIsWithinAttackRange__8CPodlingCFf(Creature* self, float time) {
    if (HasTarget(self->target1312)) {
        const ActorPtr& actor = self->target1312.actor;
        bool isCreature = false;
        if (IsSet(actor) && HasActorKind8(__rf__17safe_ptrCFv(&actor)))
            isCreature = true;
        if (isCreature) {
            if (distance(fn_800D5650(self, static_cast<ActorBase*>(TargetActor(self->target1312)))) >= 0.34906584f)
                return 0;
        }
    }
    return TargetIsWithinAttackRange__9CCreatureCFf(self, time);
}

// 0x801D7170 (244 bytes)
void AdvanceApproachMode__8CPodlingFf(Creature* self, float time) {
    ActorBase* prey = static_cast<ActorBase*>(TargetActor(self->target1312));
    if (!prey || self->ModeTime() < 2.0f || IgnoreThisTarget__9CCreatureCFRC6CActor(self, prey) || FlatDistanceSquared(self, prey) > 1.0f)
        AdvanceApproachMode__9CCreatureFf(self, time);
    else
        self->V104();
}

// 0x801D7264 (176 bytes)
int EnterRecoverOrNextBestMode__8CPodlingFv(Creature* self) {
    int changed = 0;
    if (ModeNumber(self) != 19) {
        if (ModeNumber(self) == 8 || ModeNumber(self) == 9 || ModeNumber(self) == 10)
            changed = self->V76(19);
        else
            changed = EnterRecoverOrNextBestMode__9CCreatureFv(self);
    }
    return changed;
}

// 0x801D7314 (40 bytes)
void fn_801D7314(int construct, int priority) {
    if (priority != 65535)
        return;
    if (construct == 0)
        return;
    lbl_8031EC30 = 0;
}

// 0x801D733C (72 bytes)
CreatureTable* Make__8CPodlingFPCcPCcPCc(int type, int name, int file) {
    return __ct__8CPodlingFPCcPCcPCc(static_cast<CreatureTable*>(operator new(1400)), type, name, file);
}

// 0x801D7384 (12 bytes)
const char* ModeTable__8CPodlingCFv() {
    return m_ModeTable__8CPodling;
}

// 0x801D7390 (12 bytes)
const char* ModeHierarchy__8CPodlingCFv() {
    return m_ModeHierarchy__8CPodling;
}

// 0x801D739C (32 bytes)
void EnterStunRecover__8CPodlingFR6CActor() {
    EnterStunRecoverMode__8CPodlingFv();
}

// 0x801D73BC (32 bytes)
void AdvanceStunRecover__8CPodlingFR6CActorf(Creature* self) {
    AdvanceStunRecoverMode__8CPodlingFf(self);
}

// 0x801D73DC (32 bytes)
void ExitStunRecover__8CPodlingFR6CActor() {
    ExitStunRecoverMode__8CPodlingFv();
}

// 0x801D73FC (60 bytes)
CreatureTable* __ct__8CPodlingFPCcPCcPCc(CreatureTable* self, int type, int name, int file) {
    fn_801C3840(self, type, name, file);
    self->table = __vt__8CPodling;
    return self;
}

// 0x801D7438 (48 bytes)
void __dt__8CPodlingFv(CreatureTable* self) {
    self->table = __vt__8CPodling;
    __dt__9CCreatureFv(self);
}

// 0x801D7468 (64 bytes)
int ChooseFlankAnimationOverlay__8CPodlingFv() {
    return lbl_802852A0[x_rand2(0, 0)];
}

// 0x801D74A8 (64 bytes)
int ChooseEvadeAnimationOverlay__8CPodlingFv() {
    return lbl_8028529C[x_rand2(0, 0)];
}

// 0x801D74E8 (236 bytes)
void Update__8CPodlingFf(Creature* self, float time) {
    if (m_AllCreaturesAreBrainDead__9CCreature != 0) {
        self->V76(1);
        Update__6CActorFf(self, time);
    } else if (fn_801CD7E8(self)) {
        if (HasTurnSetting(self))
            MoveTowardsTarget__9CCreatureFf(self, time);
        if (self->ModeId() != 5)
            self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D75D4 (104 bytes)
int ParseProperty__8CPodlingFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__8CPodling) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}
}
