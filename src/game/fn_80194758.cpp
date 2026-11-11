// Vexx (GJXP51)
extern "C" {
void fn_800D6998(void*);

void fn_80194758(char* self) {
    if (*(void**)(self + 0x118) == 0) {
        fn_800D6998(self);
    }
    *(float*)(*(char**)(self + 0x118) + 4) = *(float*)(self + 0x8c0);
}
}
