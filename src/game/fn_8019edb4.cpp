// Vexx (GJXP51)
extern "C" {
bool fn_8019EDB4(void* dummy, char* actor) {
    char* target = *(char**)(actor + 0x144);
    int val = target ? *(int*)target : 0;
    return val == 0x66;
}
}
