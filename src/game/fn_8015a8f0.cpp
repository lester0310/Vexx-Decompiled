extern const void* m_dynamic_cast_info__8CGameHUD;

extern "C" {
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* safePtr);

void Render__9CHudProxyFv(char* self) {
    void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(self + 0x268);
    void* target;
    if (actor != 0) {
        char* vtable = *(char**)((char*)actor + 0x260);
        int isType = 0;
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)actor + offset);
        const void* targetType = &m_dynamic_cast_info__8CGameHUD;
        if (targetType == ti) {
            isType = 1;
        } else if (ti != 0) {
            void* base = *(void**)ti;
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, base) != 0) {
                isType = 1;
            }
        }
        if (isType == 0) {
            target = 0;
        } else {
            target = actor;
        }
    } else {
        target = 0;
    }

    if (target != 0) {
        char* vtbl = *(char**)((char*)target + 0x260);
        short off = *(short*)(vtbl + 0x28);
        typedef void (*VFunc)(void*);
        VFunc fn = *(VFunc*)(vtbl + 0x2c);
        fn((char*)target + off);
    }
}
}
