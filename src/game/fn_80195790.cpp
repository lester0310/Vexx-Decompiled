// Vexx (GJXP51)
extern "C" {
void fn_80195790(char* self) {
    char* target = *(char**)(self + 0x144);
    int valid = 1;
    if (target == 0) {
        valid = 0;
    }
    if (valid) {
        *(int*)(target + 0x24) = 1;
    }
}
}
