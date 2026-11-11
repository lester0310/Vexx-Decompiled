// Vexx (GJXP51) - Span Area 1: fn_8015cfac
// Address: 0x8015CFAC - 0x8015CFDC (size 0x30)
// Symbol: fn_8015CFAC (fn_8015CFAC)



extern "C" {
extern char lbl_802B3010[];
void fn_8012FFD8(void *self, void *arg1);

void fn_8015CFAC(void *self, void *arg1) {
    char *bytes = (char *)self;
    *(void **)(bytes + 0x4C) = lbl_802B3010;
    fn_8012FFD8(self, arg1);
}
}
