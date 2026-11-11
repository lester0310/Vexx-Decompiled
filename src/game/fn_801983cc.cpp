// Vexx (GJXP51)
extern "C" {
bool fn_801983CC(char* self) {
    char* target = *(char**)(self + 0x144);
    unsigned int val = target ? *(unsigned int*)target : 0;
    return (val - 0xdc) <= 3;
}
}
