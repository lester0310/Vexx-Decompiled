// Vexx (GJXP51) - Electricute: creation and modes
// Range: 0x801C20CC - 0x801C27F4 (1832 bytes, 19 functions)
// Built with -mps-float. Owns .rodata 0x80282F54-0x80282F7C, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C20CC (104 bytes)
void __dt__9CBlastBugFv(ElectricuteTable* self, int flags) {
    self->table = __vt__9CBlastBug;
    destroyPointer(&self->lightning, 2);
    destroyPointer(&self->partner, 2);
    destroyPointer(&self->view.actor, 2);
    destroyCreature(self, flags);
}

// 0x801C2134 (172 bytes)
ElectricuteTable* Make__9CBlastBugFPCcPCcPCc(int type, int name, int file) {
    ElectricuteTable* self = static_cast<ElectricuteTable*>(operator new(1456));
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__9CBlastBug;
    PlayerAngle& view = self->view;
    constructPointer(&view.actor, 0);
    view.angle = -1.0f;
    constructPointer(&self->partner, 0);
    constructPointer(&self->lightning, 0);
    self->chargeAnimation = -1;
    self->chargeTime = -1.0f;
    self->leads = 0;
    return self;
}

// 0x801C21E0 (72 bytes)
void Setup__9CBlastBugFv(Electricute* self) {
    Setup__9CCreatureFv(self);
    PlayerAngle& view = self->view;
    link__t8safe_ptr1Z6CActorP6CActor(&view.actor, self);
    view.angle = -1.0f;
}

// 0x801C2228 (124 bytes)
void HandleChangeInUpdateStatus__9CBlastBugFi(Electricute* self, int entering) {
    HandleChangeInUpdateStatus__9CCreatureFi(self, entering);
    Level* level = self->level;
    if (!entering) {
        removeActor(Electricutes(level), self);
        if (IsSet(self->partner))
            BreakFromBuddy__9CBlastBugFv(self);
    } else {
        addActor(Electricutes(level), self);
    }
}

// 0x801C22A4 (100 bytes)
void End__9CBlastBugFv(Electricute* self) {
    if (IsSet(self->partner))
        BreakFromBuddy__9CBlastBugFv(self);
    removeActor(Electricutes(self->level), self);
    End__6CActorFv(self);
}

// 0x801C2308 (104 bytes)
int ParseProperty__9CBlastBugFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__9CBlastBug) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801C2370 (12 bytes)
const char* ModeTable__9CBlastBugCFv() {
    return m_ModeTable__9CBlastBug;
}

// 0x801C237C (12 bytes)
const char* ModeHierarchy__9CBlastBugCFv() {
    return m_ModeHierarchy__9CBlastBug;
}

// 0x801C2388 (156 bytes)
int IsOutsideLeashRange__9CBlastBugCFv(Electricute* self) {
    if (IsOutsideLeashRange__9CCreatureCFv(self)) {
        const ActorPtr& partner = self->partner;
        if (IsSet(partner))
            return static_cast<Creature*>(__cl__Ct8safe_ptr1Z6CActor(&partner))->V143(&__rf__17safe_ptrCFv(&partner)->Position());
        return 1;
    }
    return 0;
}

// 0x801C2424 (176 bytes)
void fn_801C2424(Electricute* self) {
    if (self->ModeId() == 7) {
        if (self->chargeTime > 0.5f) {
            StopOverlay(self);
        } else {
            self->V76(0);
            self->V76(7);
        }
    }
}

// 0x801C24D4 (136 bytes)
void HandleAttackFromPlayer__9CBlastBugFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Electricute* self, int a, int kind, float* value) {
    if (kind != 8 && AngleOf(self->view) < 1.5707964f)
        *value = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, a, kind, value);
}

// 0x801C255C (148 bytes)
int BounceAndDamagePlayerOnCollision__9CBlastBugCFv(Electricute* self) {
    int ahead = 0;
    if (ModeNumber(self) != 8 && ModeNumber(self) != 10 && AngleOf(self->view) < 1.5707964f)
        ahead = 1;
    return ahead;
}

// 0x801C25F0 (72 bytes)
int ShouldIgnoreObstacleHandling__9CBlastBugCFv(Electricute* self) {
    int charging = 0;
    if (self->ModeId() == 7 && IsSet(self->partner))
        charging = 1;
    return charging;
}

// 0x801C2638 (140 bytes)
void BreakFromBuddy__9CBlastBugFv(Electricute* self) {
    __rf__17safe_ptrCFv(&self->lightning)->V55();
    Electricute* partner = PartnerOf(self);
    linkPointer(&partner->lightning, 0);
    linkPointer(&partner->partner, 0);
    linkPointer(&self->lightning, 0);
    linkPointer(&self->partner, 0);
}

// 0x801C26C4 (8 bytes)
int EnterFlankOrNextBestMode__9CBlastBugFv() {
    return 0;
}

// 0x801C26CC (72 bytes)
int EnterAttackOrNextBestMode__9CBlastBugFv(Electricute* self) {
    int paired = IsSet(self->partner);
    int result = 0;
    if (!paired)
        result = EnterAttackOrNextBestMode__9CCreatureFv(self);
    return result;
}

// 0x801C2714 (120 bytes)
void AdvanceFlankMode__9CBlastBugFf(Electricute* self, float time) {
    self->bodyScale = 1.0f;
    self->chargeTime += time;
    if (self->chargeTime > 0.5f) {
        self->chargeAnimation = -1;
        self->chargeTime = -1.0f;
        self->V76(4);
    }
}

// 0x801C278C (60 bytes)
void EnterDieMode__9CBlastBugFv(Creature* self) {
    EnterDieMode__9CCreatureFv(self);
    removeActor(Electricutes(self->level), self);
}

// 0x801C27C8 (44 bytes)
void fn_801C27C8() {
    fn_801C204C(1, 0xFFFF);
}
}
