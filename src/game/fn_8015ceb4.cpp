// Vexx (GJXP51) - Span Area 1: fn_8015ceb4
// Address: 0x8015CEB4
// Symbol: fn_8015CEB4

extern "C" {
extern void* lbl_802B3010;
void fn_8012FFD8(void* self);

void fn_8015CEB4(char* self) {
    *(void**)(self + 0x4C) = &lbl_802B3010;
    fn_8012FFD8(self);
}
}
