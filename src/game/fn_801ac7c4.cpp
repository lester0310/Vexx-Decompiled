extern "C" {
void* fn_801ACA04(void*);
void fn_80215258(float, float);

void fn_801AC7C4(void* self, float arg1, float arg2) {
    volatile int pad[3];
    if (fn_801ACA04(self) != 0) {
        fn_801ACA04(self);
        fn_80215258(arg1, arg2);
    }
}
}
