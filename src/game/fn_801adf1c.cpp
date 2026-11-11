// Vexx (GJXP51) - Span Area 1: fn_801adf1c
// Address: 0x801ADF1C - 0x801ADF7C (size 0x60)
// Symbol: fn_801ADF1C (fn_801ADF1C)

extern "C" {
int fn_802547E0(void*, void*);
void fn_80254298(void*, void*);

int fn_801ADF1C(char* self, char* arg) {
    int ret = 0;
    char* target = self + 0x2F8;
    if (fn_802547E0(target, arg) == 0 && arg[0x30] == 0) {
        fn_80254298(target, arg);
        ret = 1;
    }
    return ret;
}
}
