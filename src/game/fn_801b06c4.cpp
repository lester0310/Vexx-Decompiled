// Vexx (GJXP51) - Span Area 1: fn_801b06c4
// Address: 0x801B06C4 - 0x801B06DC (size 0x18)
// Symbol: fn_801B06C4 (fn_801B06C4)



extern "C" {
extern const float lbl_80281604;

void fn_801B06C4(void* object) {
    char* bytes = (char*)object;
    *(unsigned int*)(bytes + 0x578) = 1;
    *(float*)(bytes + 0x590) = lbl_80281604;
}
}
