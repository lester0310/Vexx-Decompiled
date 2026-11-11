// Vexx (GJXP51)
extern "C" {
int fn_8017A784();

int fn_80197030(char* self) {
    int res = 0;
    if (*(int*)(self + 0x8ac) == 1) {
        if (fn_8017A784() != 0) {
            res = 1;
        }
    }
    return res;
}
}
