// Vexx (GJXP51) - Span Area 1: fn_80196014
// Address: 0x80196014
// Symbol: fn_80196014

extern "C" {
void SetCurrentWalkAnim__13CPlayerObjectF13eMascotAIModei(void* self, int arg);

void fn_80196014(char* self) {
    *(int*)(self + 0x8AC) = 3;
    SetCurrentWalkAnim__13CPlayerObjectF13eMascotAIModei(self, 3);
}
}
