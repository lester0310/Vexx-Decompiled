// Vexx (GJXP51)
extern "C" {
int fn_801B5884(char* self) {
    int* s = *(int**)(self + 0x144);
    int v = 0;
    int ret = 0;
    int b = (s == 0);
    if (!b) v = *s;
    if (v == 0x1B) goto yes;
    int v2;
    v2 = 0;
    if (!b) v2 = *s;
    if (v2 == 0x1C) {
    yes:
        ret = 1;
    }
    return ret;
}
}
