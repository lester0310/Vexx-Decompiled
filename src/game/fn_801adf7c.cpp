// Vexx (GJXP51) - Span Area 1: fn_801adf7c
// Address: 0x801ADF7C - 0x801ADFD0 (size 0x54)
// Symbol: fn_801ADF7C (fn_801ADF7C)

extern "C" {
int fn_802547E0(void*, void*);
void fn_8025442C(void*, void*);

int fn_801ADF7C(char* self, char* arg) {
    int ret = 0;
    char* target = self + 0x2F8;
    if (fn_802547E0(target, arg) != 0) {
        fn_8025442C(target, arg);
        ret = 1;
    }
    return ret;
}
}
