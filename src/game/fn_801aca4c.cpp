// Vexx (GJXP51)
extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);

void HaltYTravel__13CJinxedCameraFv(char* self) {
    void* ptr = self + 0x7A4;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(ptr) != 0) {
        char* actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(ptr);
        *(int*)(actor + 0x6F0) = 1;
    }
}
}
