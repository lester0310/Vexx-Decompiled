// Vexx (GJXP51) - Span Area 1: SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode
// Address: 0x80197860 - 0x8019787C (size 0x1C)
// Symbol: SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode (SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode)



extern "C" {
void SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode(void* object, unsigned int value) {
    char* bytes = (char*)object;

    if (value != 0) {
        *(unsigned int*)(bytes + 0x83C) = value;
    } else {
        *(unsigned int*)(bytes + 0x83C) = 0x6C;
    }
}
}
