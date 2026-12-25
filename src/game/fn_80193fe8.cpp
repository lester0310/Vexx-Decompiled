// Vexx (GJXP51) - Span Area 1: fn_80193fe8
// Address: 0x80193FE8 - 0x80194028 (size 0x40)
// Symbol: LedgePullupExit__13CPlayerObjectFR6CActor (LedgePullupExit__13CPlayerObjectFR6CActor)



extern "C" {
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(
    void *actor, unsigned int setting);

void LedgePullupExit__13CPlayerObjectFR6CActor(void *actor) {
    *(unsigned int *)((char *)actor + 0x44) &= ~0x2;
    *(unsigned int *)((char *)actor + 0x40) |= 0x20;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(actor, 0x40000);
}
}
