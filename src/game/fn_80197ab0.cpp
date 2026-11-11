extern const void* m_dynamic_cast_info__13CJinxedCamera;

extern "C" {
void* Camera__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void link__t8safe_ptr1Z6CActorP6CActor(void* safePtr, void* actor);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* safePtr);

void* fn_80197AB0(void* player) {
    void* cam;
    char* p = (char*)player;
    char* safePtr = p + 0x864;
    if (*(int*)(safePtr + 8) == 0) {
        cam = Camera__6CLevelCFi(*(void**)(p + 0x58), 0);
        void* target;
        if (cam != 0) {
            char* vtable = *(char**)((char*)cam + 0x260);
            int isType = 0;
            short offset = *(short*)(vtable + 8);
            typedef void* (*GetTI)(void*);
            GetTI getTI = *(GetTI*)(vtable + 0xC);
            void* ti = getTI((char*)cam + offset);
            const void* targetType = &m_dynamic_cast_info__13CJinxedCamera;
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
                target = cam;
            }
        } else {
            target = 0;
        }
        link__t8safe_ptr1Z6CActorP6CActor(safePtr, target);
    }
    return __opP6CActor__Ct8safe_ptr1Z6CActor(p + 0x864);
}
}
