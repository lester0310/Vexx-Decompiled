extern "C" {
void* fn_801ACA04(void*);
void fn_8021528C(float, float);

void fn_801AC764(void* self, float arg1, float arg2) {
    volatile int pad[3];
    if (fn_801ACA04(self) != 0) {
        fn_801ACA04(self);
        fn_8021528C(arg1, arg2);
    }
}
}
