// Vexx (GJXP51) - Span Area 1: fn_801b0a98
// Address: 0x801B0A98 - 0x801B0AA8 (size 0x10)
// Symbol: TurnOnCollisionWithPlayer__Q26Bosses10CMummyBallFv (TurnOnCollisionWithPlayer__Q26Bosses10CMummyBallFv)



extern "C" {
void TurnOnCollisionWithPlayer__Q26Bosses10CMummyBallFv(void* object) {
    unsigned int* flags = (unsigned int*)((char*)object + 0x224);
    *flags &= ~0x8U;
}
}
