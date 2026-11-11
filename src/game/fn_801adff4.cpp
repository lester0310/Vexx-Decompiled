// Vexx (GJXP51)
extern "C" {
void fn_80116BB0(void* self);

void fn_801ADFF4(char* self) {
    fn_80116BB0(self);
    *(int*)(self + 0x2F4) = 0;
}
}
