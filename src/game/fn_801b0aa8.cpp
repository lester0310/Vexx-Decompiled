// Vexx (GJXP51) - Span Area 1: fn_801b0aa8
// Address: 0x801B0AA8 - 0x801B0AB8 (size 0x10)
// Symbol: TurnOffCollisionWithPlayer__Q26Bosses10CMummyBallFf (TurnOffCollisionWithPlayer__Q26Bosses10CMummyBallFf)



extern "C" {
void TurnOffCollisionWithPlayer__Q26Bosses10CMummyBallFf(void* object) {
    unsigned int* flags = (unsigned int*)((char*)object + 0x224);
    *flags |= 0x8U;
}
}
