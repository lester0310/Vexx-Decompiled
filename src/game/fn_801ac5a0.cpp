// Vexx (GJXP51)
extern "C" {
void* fn_801ACA04(void*);
void fn_802152B8(void*, float, float, float, float);

void SetFollowRadii__13CJinxedCameraFffff(void* self, float f1, float f2, float f3, float f4) {
    float stack_pad[8];
    (void)stack_pad;
    if (fn_801ACA04(self) != 0) {
        fn_802152B8(fn_801ACA04(self), f1, f2, f3, f4);
    }
}
}
