// Vexx (GJXP51) - Span Area 1: fn_80197860
// Address: 0x80197860 - 0x8019787C (size 0x1C)
// Symbol: fn_80197860 (fn_80197860)



extern "C" {
void fn_80197860(void* object, unsigned int value) {
    char* bytes = (char*)object;

    if (value != 0) {
        *(unsigned int*)(bytes + 0x83C) = value;
    } else {
        *(unsigned int*)(bytes + 0x83C) = 0x6C;
    }
}
}
