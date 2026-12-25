// Vexx (GJXP51)
extern "C" {
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* self);
void HaltMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(void* actor);

void EndFollowMaintainRelativeVectorToFocusActor__13CJinxedCameraFv(char* self) {
    void* ptr = self + 0x7A4;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(ptr) != 0) {
        void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(ptr);
        HaltMaintainingRelativeVector__25CFreeFollowCameraBehaviorFv(actor);
    }
}
}
