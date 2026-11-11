// Vexx (GJXP51) - Span Area 1: fn_80196014
// Address: 0x80196014
// Symbol: fn_80196014

extern "C" {
void fn_80181688(void* self, int arg);

void fn_80196014(char* self) {
    *(int*)(self + 0x8AC) = 3;
    fn_80181688(self, 3);
}
}
