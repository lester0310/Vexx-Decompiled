// Vexx (GJXP51) - Span Area 1: fn_8015d4c4
// Address: 0x8015D4C4
// Symbol: __dt__14CLetterBoxBarsFv

extern "C" {
extern void* lbl_802B3070;
void __dt__13CScreenSpriteFv(void* self);

void __dt__14CLetterBoxBarsFv(char* self) {
    *(void**)(self + 0x4C) = &lbl_802B3070;
    __dt__13CScreenSpriteFv(self);
}
}
