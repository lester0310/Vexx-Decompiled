struct Vec3 {
    float x, y, z;
};

extern "C" {
extern Vec3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
extern const float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern const float lbl_8027C350;
extern char m_dynamic_cast_info__13CJinxedCamera;

void* Camera__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const void* target, const void* base);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
void FirstPersonOff__13CJinxedCameraFv(void* cam);

void MonkeyBarIdleExit__13CPlayerObjectFR6CActor(char* self) {
    *(Vec3*)(self + 0x37E0) = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    *(int*)(self + 0xFBC) = 0;
    *(Vec3*)(self + 0x37E0) = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

    char* pA4 = *(char**)(self + 0xA4);
    char* p0C = *(char**)(pA4 + 0x0C);
    char* obj = *(char**)(p0C + 0x08);
    char* vt = *(char**)(obj + 0x34);
    typedef void (*VFn)(void*, float);
    ((VFn)*(void**)(vt + 0x14))(obj + *(short*)(vt + 0x10), fPLAYER_COLL_SPHERE_HEAD_RADIUS);

    *(float*)(self + 0x894) = lbl_8027C350;
    if (*(int*)(self + 0xBDC) != 0) {
        *(int*)(self + 0xBDC) = 0;
        char* sp = self + 0x864;
        char* sp2 = sp;
        if (*(int*)(sp + 8) == 0) {
            char* cam = (char*)Camera__6CLevelCFi(*(void**)(self + 0x58), 0);
            void* target;
            if (cam != 0) {
                char* vt2 = *(char**)(cam + 0x260);
                typedef const void* (*InfoFn)(void*);
                const void* info = ((InfoFn)*(void**)(vt2 + 0x0C))(cam + *(short*)(vt2 + 0x08));
                const void* tt = &m_dynamic_cast_info__13CJinxedCamera;
                int ok = (tt == info) ||
                    (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(tt, *(const void* const*)info) != 0);
                if (ok == 0) target = 0; else target = cam;
            } else {
                target = 0;
            }
            link__t8safe_ptr1Z6CActorP6CActor(sp, target);
            sp = 0;
        }
        FirstPersonOff__13CJinxedCameraFv(__opP6CActor__Ct8safe_ptr1Z6CActor(sp2));
        *(int*)(self + 0xBDC) = 0;
        sp = 0;
    }
}
}
