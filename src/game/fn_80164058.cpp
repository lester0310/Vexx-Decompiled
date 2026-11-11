// Vexx (GJXP51) - Span Area 1: fn_80164058
// Address: 0x80164058 - 0x80164074 (size 0x1C)
// Symbol: fn_80164058 (fn_80164058)



struct Data {
    unsigned int a;
    unsigned int b;
};

extern "C" {
extern const Data lbl_80276D18[];

unsigned int fn_80164058(void *self) {
    unsigned int index = *(unsigned int *)((char *)self + 4);
    return lbl_80276D18[index].b;
}
}
