// Vexx (GJXP51) - Span Area 1: fn_8015f254
// Address: 0x8015F254 - 0x8015F284 (size 0x30)
// Symbol: fn_8015F254 (fn_8015F254)



extern "C" {
extern char lbl_802B3730[];
void __dt__6CLightFv(void *self);

void fn_8015F254(void *self) {
    char *bytes = (char *)self;
    *(void **)(bytes + 0x260) = lbl_802B3730;
    __dt__6CLightFv(self);
}
}
