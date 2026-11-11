// Vexx (GJXP51) - Span Area 1: fn_8015d4c4
// Address: 0x8015D4C4
// Symbol: fn_8015D4C4

extern "C" {
extern void* lbl_802B3070;
void fn_8012FFD8(void* self);

void fn_8015D4C4(char* self) {
    *(void**)(self + 0x4C) = &lbl_802B3070;
    fn_8012FFD8(self);
}
}
