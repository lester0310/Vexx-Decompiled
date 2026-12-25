extern "C" {
unsigned int FollowBehavior__13CJinxedCameraCFv(void* self);

int ShouldCollideWith__13CPlayerObjectCFRC6CActor(char* self, void* target) {
    if (FollowBehavior__13CJinxedCameraCFv(*(void**)(self + 0x58)) & 0x10) {
        char* cam = *(char**)(self + 0x58);
        char* obj = *(char**)(cam + 0x3ac);
        char* vtbl = *(char**)(obj + 0x260);
        short off = *(short*)(vtbl + 0x330);
        typedef int (*VFunc)(void*, void*, void*);
        VFunc fn = *(VFunc*)(vtbl + 0x334);
        if (fn(obj + off, self, target) != 0) {
            return 0;
        }
    }

    void* sub = *(void**)(self + 0x144);
    int type = sub != 0 ? *(int*)sub : 0;
    if (type == 0x29 && target == *(void**)(self + 0x3804)) {
        return 0;
    }

    return *(void**)(self + 0xd98) != target;
}
}
