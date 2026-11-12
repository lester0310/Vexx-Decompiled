// NONMATCHING: 79/80 instructions (+4 bytes)
// BLOCKER: register-matrix
// NOTES: block placement; branch offsets +0x80/+0x74/+0xb8

extern const void* m_dynamic_cast_info__13CJinxedCamera;

extern "C" {
void* Camera__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
int fn_801AB47C(void*);

int fn_80177690(void* self) {
    int ret = 0;
    void* cam = Camera__6CLevelCFi(*(void**)((char*)self + 0x58), 0);
    int isType;
    if (cam != 0) {
        char* vtable = *(char**)((char*)cam + 0x260);
        isType = 0;
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)cam + offset);
        const void* dci = &m_dynamic_cast_info__13CJinxedCamera;
        if (dci == ti) {
            isType = 1;
        } else if (ti != 0) {
            void* base = *(void**)ti;
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(dci, base) != 0) {
                isType = 1;
            }
        }
    }
    cam = isType ? cam : 0;
    if (cam != 0) {
        ret = 0;
        void* p = *(void**)((char*)self + 0x144);
        void* q = p;
        bool isNull = (p == 0);
        int t1 = 0;
        int t2 = 0;
        if (!isNull) t1 = *(int*)q;
        if (t1 == 1) goto matched;
        t2 = 0;
        if (!isNull) t2 = *(int*)q;
        if (t2 == 0x3F) goto matched;
        t2 = 0;
        if (!isNull) t2 = *(int*)q;
        if (t2 == 0x34) goto matched;
        t2 = 0;
        if (!isNull) t2 = *(int*)p;
        if (t2 != 0x35) goto done;

matched:
        if ((FollowBehavior__13CJinxedCameraCFv(*(void**)((char*)self + 0x58)) & 0x10) == 0) {
            if (fn_801AB47C(cam) != 0) {
                if ((FollowBehavior__13CJinxedCameraCFv(*(void**)((char*)self + 0x58)) & 0x2) == 0) {
                    ret = 1;
                }
            }
        }
    }
done:
    return ret;
}
}
