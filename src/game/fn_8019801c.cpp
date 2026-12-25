// Vexx (GJXP51)
extern "C" {
int fn_80251790(void*, int);

int ModeAfterSkidComplete__13CPlayerObjectFv(void* self) {
    if (fn_80251790((char*)self + 0x530, 7) == 0) {
        return 1;
    }
    return 0x18;
}
}
