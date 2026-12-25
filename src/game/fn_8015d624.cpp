// Vexx (GJXP51) - Span Area 1: fn_8015d624
// Address: 0x8015D624 - 0x8015D644 (size 0x20)
// Symbol: ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType (ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType)



extern const float lbl_802755D4;

extern "C" {
void ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(void* object, int mode) {
    char* bytes = (char*)object;

    if (*(int*)(bytes + 0x50) != mode) {
        *(int*)(bytes + 0x50) = mode;
        *(float*)(bytes + 0x54) = lbl_802755D4;
    }
}
}
