// Vexx (GJXP51) - Span Area 1: fn_8015d568
// Address: 0x8015D568 - 0x8015D5C4 (size 0x5C)
// Symbol: Show__14CLetterBoxBarsFv (Show__14CLetterBoxBarsFv)



extern const float lbl_802755CC;

extern "C" {
void ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(void* object, int mode);

void Show__14CLetterBoxBarsFv(void* object) {
    char* bytes = (char*)object;
    int mode = *(int*)(bytes + 0x50);
    switch (mode) {
    case 0:
    case 2:
    default:
        break;
    case 1:
    case 3: {
        int target_mode = 3;
        if (*(float*)(bytes + 0x58) > lbl_802755CC) {
            target_mode = 0;
        }
        ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(object, target_mode);
        break;
    }
    }
}
}
