// Vexx (GJXP51) - Span Area 1: fn_801adf1c
// Address: 0x801ADF1C - 0x801ADF7C (size 0x60)
// Symbol: fn_801ADF1C (fn_801ADF1C)

extern "C" {
int fn_802547E0(void*);
void fn_80254298(void*, void*);

int fn_801ADF1C(char* self, char* arg) {
    register char* a asm("r31") = arg;
    register char* target asm("r30") = self + 0x2F8;
    int res = fn_802547E0(target);
    register int ret asm("r29") = 0;
    if (res == 0 && a[0x30] == 0) {
        fn_80254298(target, a);
        ret = 1;
    }
    return ret;
}
}
