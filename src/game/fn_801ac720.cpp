// Vexx (GJXP51)
extern "C" {
void* fn_801ACA04(void* self);
void fn_802153F8(void* actor, void* arg);

void DoResetFollowCoordinates__13CJinxedCameraFv(char* self) {
    if (fn_801ACA04(self) != 0) {
        void* actor = fn_801ACA04(self);
        fn_802153F8(actor, self + 0x48);
    }
}
}
