// Vexx (GJXP51) - Span Area 1: fn_80196f14
// Address: 0x80196F14 - 0x80196F7C (size 0x68)
// Symbol: fn_80196F14 (fn_80196F14)

extern "C" {
extern float lbl_802A7A40;
void fn_80197548(void* self, float val);

void fn_80196F14(void* self, char* param) {
    if (*(int*)((char*)self + 0x8AC) == 2) {
        fn_80197548(self, lbl_802A7A40 * *(float*)((char*)self + 0x4A4));
    } else {
        fn_80197548(self, *(float*)(param + 4));
    }
    *(float*)(*(int*)((char*)self + 0x114) + 0x14) = *(float*)(param + 8);
}
}
