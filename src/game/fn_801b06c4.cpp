// Vexx (GJXP51) - Span Area 1: fn_801b06c4
// Address: 0x801B06C4 - 0x801B06DC (size 0x18)
// Symbol: ExitSlamAttackJumpMode__Q26Bosses6CMummyFv (ExitSlamAttackJumpMode__Q26Bosses6CMummyFv)



extern "C" {
extern const float lbl_80281604;

void ExitSlamAttackJumpMode__Q26Bosses6CMummyFv(void* object) {
    char* bytes = (char*)object;
    *(unsigned int*)(bytes + 0x578) = 1;
    *(float*)(bytes + 0x590) = lbl_80281604;
}
}
