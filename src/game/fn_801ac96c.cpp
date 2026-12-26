// Vexx (GJXP51)
extern "C" {
int Flags__6CLevelCFv(void*);
void* fn_801ACA04(void*);
void* fn_801ACA28(void*);
void fn_8020F4F4(void*);
void fn_801ADFD0(void*);

void RemoveAllActorsToKeepInView__13CJinxedCameraFv(char* self) {
    void* camera = *(void**)(self + 0x58);
    if ((Flags__6CLevelCFv(camera) & 0x10) == 0) {
        fn_8020F4F4(fn_801ACA04(self));
    } else {
        fn_801ADFD0(fn_801ACA28(self));
    }
}
}
