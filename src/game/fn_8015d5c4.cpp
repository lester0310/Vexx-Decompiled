// Vexx (GJXP51) - Span Area 1: fn_8015d5c4
// Address: 0x8015D5C4 - 0x8015D624 (size 0x60)
// Symbol: Hide__14CLetterBoxBarsFv (Hide__14CLetterBoxBarsFv)



extern const float lbl_802755D0;

extern "C" {
void ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(void* object, int mode);

void Hide__14CLetterBoxBarsFv(void* object) {
    char* bytes = (char*)object;
    int mode = *(int*)(bytes + 0x50);
    switch (mode) {
    case 1:
    default:
        break;
    case 0:
    case 2: {
        int target_mode = 3;
        if (*(float*)(bytes + 0x58) > lbl_802755D0) {
            target_mode = 1;
        }
        ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(object, target_mode);
        break;
    }
    }
}
}
