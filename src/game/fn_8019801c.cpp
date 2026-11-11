// Vexx (GJXP51)
extern "C" {
int fn_80251790(void*, int);

int fn_8019801C(void* self) {
    if (fn_80251790((char*)self + 0x530, 7) == 0) {
        return 1;
    }
    return 0x18;
}
}
