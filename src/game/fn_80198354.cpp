// Vexx (GJXP51)
extern "C" {
bool fn_80198354(char* self) {
    char* target = *(char**)(self + 0x144);
    int val = 0;
    if (target) {
        val = *(int*)target;
    }
    return val >= 0x26 && val <= 0x28;
}
}
