// Vexx (GJXP51) - Span Area 1: fn_801b4d04
// Address: 0x801B4D04 - 0x801B4D1C (size 0x18)
// Symbol: ExitTauntMode__Q26Bosses6CSumo1Fv (ExitTauntMode__Q26Bosses6CSumo1Fv)



extern "C" {
extern float lbl_80281EFC;

void ExitTauntMode__Q26Bosses6CSumo1Fv(void* object) {
    char* bytes = (char*)object;
    *(unsigned int*)(bytes + 0x640) = 1;
    *(float*)(bytes + 0x384) = lbl_80281EFC;
}
}
