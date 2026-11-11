// Vexx (GJXP51) - Span Area 1: fn_801b4d04
// Address: 0x801B4D04 - 0x801B4D1C (size 0x18)
// Symbol: fn_801B4D04 (fn_801B4D04)



extern "C" {
extern float lbl_80281EFC;

void fn_801B4D04(void* object) {
    char* bytes = (char*)object;
    *(unsigned int*)(bytes + 0x640) = 1;
    *(float*)(bytes + 0x384) = lbl_80281EFC;
}
}
