// Vexx (GJXP51) - Enemy that clings to the player: creation and events
// Range: 0x801D55D8 - 0x801D58DC (772 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x80284E54-0x80284E64, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D55D8 (128 bytes)
ClingerTable* Make__11CHobbleTrodFPCcPCcPCc(int type, int name, int file) {
    ClingerTable* self = static_cast<ClingerTable*>(operator new(sizeof(ClingerTable)));
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__11CHobbleTrod;
    constructPointer(&self->joint, 0);
    self->blocked = 0;
    self->waits = 0;
    self->clingTime = -1.0f;
    return self;
}

// 0x801D5658 (4 bytes)
void DetectAndTargetPlayer__11CHobbleTrodFv() {
}

// 0x801D565C (272 bytes)
int HandleMessage__11CHobbleTrodFP6CActoriPCvPCv(Clinger* self, int a, int event) {
    int handled;
    if (event != 6) {
        handled = HandleMessage__6CActorFP6CActoriPCvPCv(self, a, event);
    } else {
        __rf__17safe_ptrCFv(&self->joint)->V55();
        link__t8safe_ptr1Z6CActorP6CActor(&self->joint, 0);
        self->V76(9);
        Creature* player = Player(self);
        float scale = player->speedScale;
        player->speedScale = scale * 0.25f;
        BounceThisAndPlayer__9CCreatureFR6CActor(self, Player(self));
        player->speedScale = scale;
        self->clingTime = -1.0f;
        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
        self->V13(6, self, lbl_802A7DD0);
        handled = 0;
    }
    return handled;
}

// 0x801D576C (232 bytes)
// Lets go of the player.
void BreakHoldOnPlayer__11CHobbleTrodFv(Clinger* self) {
    Player(self)->V54(self, 7, 0, 0);
    __rf__17safe_ptrCFv(&self->joint)->V55();
    linkPointer(&self->joint, 0);
    self->V76(1);
    self->clingTime = -1.0f;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
    self->V13(6, self, lbl_802A7DD0);
}

// 0x801D5854 (100 bytes)
void HandleDeath__11CHobbleTrodFv(Creature* self) {
    Player(self)->V54(self, 7, 0, 0);
    HandleDeath__9CCreatureFv(self);
}

// 0x801D58B8 (32 bytes)
void EnterIdleMode__11CHobbleTrodFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801D58D8 (4 bytes)
void EnterEvadeMode__11CHobbleTrodFv() {
}
}
