// Vexx (GJXP51)
extern "C" {
void* fn_801ACA04(void*);
void fn_80215298(float);

void fn_801AC824(void* self, float arg1) {
    volatile int pad;
    if (fn_801ACA04(self) != 0) {
        fn_801ACA04(self);
        fn_80215298(arg1);
    }
}
}
