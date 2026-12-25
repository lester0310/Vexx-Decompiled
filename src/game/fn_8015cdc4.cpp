// Vexx (GJXP51) - Span Area 1: fn_8015cdc4
// Address: 0x8015CDC4
// Symbol: fn_8015CDC4

extern "C" {
extern void* lbl_802B3010;
void __dt__13CScreenSpriteFv(void* self);

void fn_8015CDC4(char* self) {
    *(void**)(self + 0x4C) = &lbl_802B3010;
    __dt__13CScreenSpriteFv(self);
}
}
