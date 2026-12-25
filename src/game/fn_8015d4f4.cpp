// Vexx (GJXP51) - Span Area 1: fn_8015d4f4
// Address: 0x8015D4F4 - 0x8015D568 (size 0x74)
// Symbol: Update__14CLetterBoxBarsFf (Update__14CLetterBoxBarsFf)



extern "C" {
void ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(void* object, int mode);

void Update__14CLetterBoxBarsFf(void* object, float dt) {
    char* bytes = (char*)object;
    float next = *(float*)(bytes + 0x54) + dt;
    int mode = *(int*)(bytes + 0x50);
    *(float*)(bytes + 0x54) = next;
    switch (mode) {
    case 0:
        if (next >= *(float*)(bytes + 0x58)) {
            ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(object, 2);
        }
        break;
    case 1:
        if (next >= *(float*)(bytes + 0x58)) {
            ChangeState__14CLetterBoxBarsFQ214CLetterBoxBars9StateType(object, 3);
        }
        break;
    case 2:
    case 3:
    default:
        break;
    }
}
}
