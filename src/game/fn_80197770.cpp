// Vexx (GJXP51) - Span Area 1: UpdateTimeSinceLastLanding__13CPlayerObjectFf
// Address: 0x80197770 - 0x80197780 (size 0x10)
// Symbol: UpdateTimeSinceLastLanding__13CPlayerObjectFf (UpdateTimeSinceLastLanding__13CPlayerObjectFf)



extern "C" {
void UpdateTimeSinceLastLanding__13CPlayerObjectFf(void* object, float delta) {
    char* bytes = (char*)object;
    float* accumulated = (float*)(bytes + 0x844);

    *accumulated = *accumulated + delta;
}
}
