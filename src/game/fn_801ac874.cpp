// Vexx (GJXP51)
extern "C" {
int FollowBehavior__13CJinxedCameraCFv(void*);
void* fn_801ACA04(void*);
void* fn_801ACA28(void*);
int fn_802150D4(void*, void*, void*, void*, void*);
void fn_801ADF1C(void*, void*);

void AddActorToKeepInView__13CJinxedCameraFP6CActoriii(char* self, void* a, void* b, void* c, void* d) {
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 0x58)) & 0x10) == 0) {
        void* owner = fn_801ACA04(self);
        if (fn_802150D4(owner, a, b, c, d) != 0) {
            void* obj = fn_801ACA04(self);
            *(float*)((char*)obj + 0x6EC) = *(float*)(self + 0x758);
            fn_801ACA04(self);
        }
    } else {
        void* owner = fn_801ACA28(self);
        fn_801ADF1C(owner, a);
    }
}
}
