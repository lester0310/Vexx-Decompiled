// Vexx (GJXP51)
extern "C" {
int fn_8019837C(char* self) {
    int* ptr = *(int**)(self + 0x144);
    int type = 0;
    if (ptr != 0)
        type = *ptr;
    int res = 0;
    if (type == 2 || type == 0xe6 || type == 0xe7 || type == 0xe8 || type == 0xe9 || type == 0xea) {
        res = 1;
    }
    return res;
}
}
