// Vexx (GJXP51)
extern "C" {
void fn_801B0D64(void* self);

void fn_801B563C(char* self) {
    fn_801B0D64(self);
    *(volatile int*)(self + 0x64C) = 0;
    *(volatile int*)(self + 0x648) = 0;
}
}
