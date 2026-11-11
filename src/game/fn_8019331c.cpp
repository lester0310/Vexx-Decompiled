// Vexx (GJXP51) - Span Area 1: fn_8019331c
// Address: 0x8019331C - 0x801933F0 (size 0xD4)
// Symbol: fn_8019331C (fn_8019331C)



extern "C" {
extern const char lbl_80279EC0[];

void x_strncpy__FPcPCcUi(char *destination, const char *source,
                         unsigned int count);
char *x_strupr__FPc(char *text);
const char *x_strstr__FPCcT0(const char *text, const char *search);
void fn_800D18A0(void *self, void *resource);
void fn_800D25F8(void *self, void *arg2, void *arg3);

void fn_8019331C(void *self, void *arg2, void *arg3) {
    char filename[128];
    int isJinxModel;
    void *resource;

    x_strncpy__FPcPCcUi(filename, (const char *)arg2, 0x7F);
    filename[0x7F] = 0;
    x_strupr__FPc(filename);
    isJinxModel = x_strstr__FPCcT0(filename, lbl_80279EC0) != 0;

    resource = *(void **)((char *)self + 0xCB0);
    if (isJinxModel) {
        if (resource != 0) {
            fn_800D18A0(self, resource);
            *(void **)((char *)self + 0xCB0) = 0;
        }
    } else if (resource == 0) {
        resource = *(void **)((char *)self + 0x90);
        *(void **)((char *)self + 0x90) = 0;
        *(void **)((char *)self + 0xCB0) = resource;
    }

    fn_800D25F8(self, arg2, arg3);
}
}
