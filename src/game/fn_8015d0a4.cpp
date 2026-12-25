// Vexx (GJXP51) - Span Area 1: fn_8015d0a4
// Address: 0x8015D0A4 - 0x8015D0D4 (size 0x30)
// Symbol: fn_8015D0A4 (fn_8015D0A4)



extern "C" {
extern char lbl_802B3010[];
void __dt__13CScreenSpriteFv(void *self, void *arg1);

void fn_8015D0A4(void *self, void *arg1) {
    char *bytes = (char *)self;
    *(void **)(bytes + 0x4C) = lbl_802B3010;
    __dt__13CScreenSpriteFv(self, arg1);
}
}
