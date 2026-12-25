// Vexx (GJXP51) - Minion: creation and modes
// Range: 0x801DCC10 - 0x801DD5FC (2540 bytes, 32 functions)
// Built with -mps-float. Owns .rodata 0x80285B84-0x80285BAC, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DCC10 (48 bytes)
void __dt__13CShadowMinionFv(MinionTable* self, int) {
    self->table = __vt__13CShadowMinion;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}

// 0x801DCC40 (112 bytes)
MinionTable* Make__13CShadowMinionFPCcPCcPCc(int type, int name, int file) {
    MinionTable* self = static_cast<MinionTable*>(operator new(sizeof(MinionTable)));
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__13CShadowMinion;
    self->alertTime = 0.0f;
    self->byte947 = 1;
    return self;
}

// 0x801DCCB0 (152 bytes)
// Drops everything it holds.
void End__13CShadowMinionFv(Creature* self) {
    for (int left = DrivenMachinePartCount__6CActorCFv(self); left > 0; --left) {
        Creature* part = DrivenMachinePart__6CActorCFi(self, 0);
        if (part)
            part->V55();
        else
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80285B00);
        RemoveDrivenMachinePart__6CActorFP6CActor(self, part);
    }
    End__6CActorFv(self);
}

// 0x801DCD48 (104 bytes)
int ParseProperty__13CShadowMinionFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__13CShadowMinion))
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801DCDB0 (72 bytes)
void HandleAttackFromPlayer__13CShadowMinionFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int a, int b, float* speed) {
    if (self->ModeId() == 6)
        *speed = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, a, b, speed);
}

// 0x801DCDF8 (60 bytes)
void HandleBeingHurt__13CShadowMinionFv(Creature* self) {
    if (self->ModeId() != 6)
        HandleBeingHurt__9CCreatureFv(self);
}

// 0x801DCE34 (8 bytes)
int BounceAndDamagePlayerOnCollision__13CShadowMinionCFv() {
    return 0;
}

// 0x801DCE3C (92 bytes)
bool ShouldIgnoreObstacleHandling__13CShadowMinionCFv(Creature* self) {
    return ModeNumber(self) == 19 || ModeNumber(self) == 20 || ModeNumber(self) == 21;
}

// 0x801DCE98 (56 bytes)
void EnterRecoverOrNextBestMode__13CShadowMinionFv(Creature* self) {
    self->V76(6);
}

// 0x801DCED0 (92 bytes)
void DoIdle__13CShadowMinionFv(Creature* self) {
    int mode = x_rand2(0, 4) == 0 ? 1 : 22;
    self->V76(mode);
}

// 0x801DCF2C (116 bytes)
void AdvanceIdleMode__13CShadowMinionFf(Creature* self, float time) {
    if (self->countdown.expired) {
        self->V76(0);
        self->V126();
    } else {
        AdvanceIdleMode__9CCreatureFf(self, time);
    }
}

// 0x801DCFA0 (208 bytes)
void EnterApproachMode__13CShadowMinionFv(Creature* self) {
    self->StartCountdown(self->range704.Pick());
    SetTargets__10CGeneralAiFP6CActor(self, Player(self));
}

// 0x801DD070 (4 bytes)
void EnterIdleLookMode__13CShadowMinionFv() {
}

// 0x801DD074 (68 bytes)
void AdvanceIdleLookMode__13CShadowMinionFf(Creature* self) {
    if (self->animationDone)
        self->V101();
}

// 0x801DD0B8 (4 bytes)
void ExitIdleLookMode__13CShadowMinionFv() {
}

// 0x801DD0BC (32 bytes)
void EnterSwingLowMode__13CShadowMinionFv(Creature* self) {
    EnableWeaponPlayerCollision__13CShadowMinionFv(self);
}

// 0x801DD0DC (172 bytes)
void AdvanceSwingLowMode__13CShadowMinionFf(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    if (self->animationDone) {
        if (Player(self)->InvulnerableTime() > 0.0f)
            self->V76(13);
        else
            self->V76(6);
    }
}

// 0x801DD188 (32 bytes)
void ExitSwingLowMode__13CShadowMinionFv(Creature* self) {
    DisableWeaponPlayerCollision__13CShadowMinionFv(self);
}

// 0x801DD1A8 (32 bytes)
void EnterSwingHighMode__13CShadowMinionFv(Creature* self) {
    EnableWeaponPlayerCollision__13CShadowMinionFv(self);
}

// 0x801DD1C8 (172 bytes)
void AdvanceSwingHighMode__13CShadowMinionFf(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    if (self->animationDone) {
        if (Player(self)->InvulnerableTime() > 0.0f)
            self->V76(13);
        else
            self->V76(6);
    }
}

// 0x801DD274 (32 bytes)
void ExitSwingHighMode__13CShadowMinionFv(Creature* self) {
    DisableWeaponPlayerCollision__13CShadowMinionFv(self);
}

// 0x801DD294 (32 bytes)
void EnterThrowMode__13CShadowMinionFv(Creature* self) {
    EnableWeaponPlayerCollision__13CShadowMinionFv(self);
}

// 0x801DD2B4 (192 bytes)
void AdvanceThrowMode__13CShadowMinionFf(Creature* self) {
    SetTargets__10CGeneralAiFP6CActor(self, Player(self));
    if (self->animationDone) {
        if (Player(self)->InvulnerableTime() > 0.0f)
            self->V76(13);
        else
            self->V76(6);
    }
}

// 0x801DD374 (4 bytes)
void ExitThrowMode__13CShadowMinionFv() {
}

// 0x801DD378 (96 bytes)
void EnableWeaponPlayerCollision__13CShadowMinionFv(Creature* self) {
    int count = DrivenMachinePartCount__6CActorCFv(self);
    for (int i = 0; i < count; i++)
        DrivenMachinePart__6CActorCFi(self, i)->settings548 &= ~8;
}

// 0x801DD3D8 (96 bytes)
void DisableWeaponPlayerCollision__13CShadowMinionFv(Creature* self) {
    int count = DrivenMachinePartCount__6CActorCFv(self);
    for (int i = 0; i < count; i++)
        DrivenMachinePart__6CActorCFi(self, i)->settings548 |= 8;
}

// 0x801DD438 (68 bytes)
void AdvanceEvadeMode__13CShadowMinionFf(Creature* self) {
    if (self->countdown.expired)
        self->V106();
}

// 0x801DD47C (60 bytes)
void ExitEvadeMode__13CShadowMinionFv(Creature* self) {
    ExitEvadeMode__9CCreatureFv(self);
    self->speedScale = 1.0f;
    self->speedRate = 1.0f;
}

// 0x801DD4B8 (4 bytes)
void EnterIdleAttackMode__13CShadowMinionFv() {
}

// 0x801DD4BC (180 bytes)
void AdvanceIdleAttackMode__13CShadowMinionFf(Creature* self) {
    if (Player(self)->InvulnerableTime() == 0.0f) {
        if (self->V120())
            self->V103();
        else
            self->V101();
    }
}

// 0x801DD570 (4 bytes)
void ExitIdleAttackMode__13CShadowMinionFv() {
}

// 0x801DD574 (136 bytes)
void EnterAttackOrNextBestMode__13CShadowMinionFv(Creature* self) {
    if (!(Player(self)->InvulnerableTime() > 0.0f))
        EnterAttackOrNextBestMode__9CCreatureFv(self);
    else
        self->V76(23);
}
}
