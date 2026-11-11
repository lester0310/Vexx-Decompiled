// Vexx (GJXP51)
extern "C" {
void* fn_801ACA04(void*);
void fn_8021553C(float);

void fn_801AC6D0(void* self, float arg1) {
    volatile int pad;
    if (fn_801ACA04(self) != 0) {
        fn_801ACA04(self);
        fn_8021553C(arg1);
    }
}
}
