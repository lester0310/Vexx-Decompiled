// Vexx (GJXP51) - Span Area 1: fn_8015d4c4
// Address: 0x8015D4C4
// Symbol: __dt__14CLetterBoxBarsFv

extern "C" {
extern void* __vt__14CLetterBoxBars;
void __dt__13CScreenSpriteFv(void* self);

void __dt__14CLetterBoxBarsFv(char* self) {
    *(void**)(self + 0x4C) = &__vt__14CLetterBoxBars;
    __dt__13CScreenSpriteFv(self);
}
}
