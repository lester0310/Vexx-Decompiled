struct Vec3 {
    float x, y, z;
};

extern "C" {
extern Vec3 lbl_8031E410;
extern const float lbl_802A7A28;
extern const float lbl_8027C350;
extern char m_dynamic_cast_info__13CJinxedCamera;

void* Camera__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const void* target, const void* base);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
void fn_801AB574(void* cam);

static inline void* DynamicCastToCamera(char* actor) {
    if (actor == 0)
        return 0;
    typedef const void* (*InfoFn)(void*);
    char* vt = *(char**)(actor + 0x260);
    const void* info = ((InfoFn)*(void**)(vt + 0x0C))(actor + *(short*)(vt + 0x08));
    int ok = 0;
    if (info == &m_dynamic_cast_info__13CJinxedCamera ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             &m_dynamic_cast_info__13CJinxedCamera, *(const void* const*)info) != 0)) {
        ok = 1;
    }
    return ok ? (void*)actor : 0;
}

void fn_80189BE4(char* self) {
    *(Vec3*)(self + 0x37E0) = lbl_8031E410;
    *(int*)(self + 0xFBC) = 0;
    *(Vec3*)(self + 0x37E0) = lbl_8031E410;

    char* pA4 = *(char**)(self + 0xA4);
    char* p0C = *(char**)(pA4 + 0x0C);
    char* obj = *(char**)(p0C + 0x08);
    char* vt = *(char**)(obj + 0x34);
    typedef void (*VFn)(void*, float);
    ((VFn)*(void**)(vt + 0x14))(obj + *(short*)(vt + 0x10), lbl_802A7A28);

    *(float*)(self + 0x894) = lbl_8027C350;
    if (*(int*)(self + 0xBDC) != 0) {
        *(int*)(self + 0xBDC) = 0;
        char* sp = self + 0x864;
        if (*(int*)(sp + 8) == 0) {
            char* cam = (char*)Camera__6CLevelCFi(*(void**)(self + 0x58), 0);
            link__t8safe_ptr1Z6CActorP6CActor(sp, DynamicCastToCamera(cam));
        }
        fn_801AB574(__opP6CActor__Ct8safe_ptr1Z6CActor(sp));
        *(int*)(self + 0xBDC) = 0;
    }
}
}
