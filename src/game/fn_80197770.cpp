// Vexx (GJXP51) - Span Area 1: fn_80197770
// Address: 0x80197770 - 0x80197780 (size 0x10)
// Symbol: fn_80197770 (fn_80197770)



extern "C" {
void fn_80197770(void* object, float delta) {
    char* bytes = (char*)object;
    float* accumulated = (float*)(bytes + 0x844);

    *accumulated = *accumulated + delta;
}
}
