// Vexx (GJXP51) - Span Area 1: fn_801adf7c
// Address: 0x801ADF7C - 0x801ADFD0 (size 0x54)
// Symbol: fn_801ADF7C (fn_801ADF7C)

extern "C" {
int fn_802547E0(void*);
void fn_8025442C(void*, void*);

int fn_801ADF7C(char* self, char* arg) {
    register char* a asm("r30") = arg;
    register char* target asm("r31") = self + 0x2F8;
    register int ret asm("r29") = 0;
    if (fn_802547E0(target) != 0) {
        fn_8025442C(target, a);
        ret = 1;
    }
    return ret;
}
}
