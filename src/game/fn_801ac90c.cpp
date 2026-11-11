extern "C" {
unsigned int FollowBehavior__13CJinxedCameraCFv(const void*);
void* fn_801ACA04(void*);
void* fn_801ACA28(void*);
void fn_802151DC(void*, void*);
void fn_801ADF7C(void*, void*);
void fn_801AC90C(void* obj, void* arg2);
}

void fn_801AC90C(void* obj, void* arg2) {
    void* camera = *(void**)((char*)obj + 0x58);
    if ((FollowBehavior__13CJinxedCameraCFv(camera) & 0x10) == 0) {
        void* res = fn_801ACA04(obj);
        fn_802151DC(res, arg2);
    } else {
        void* res = fn_801ACA28(obj);
        fn_801ADF7C(res, arg2);
    }
}
