extern const void* m_dynamic_cast_info__13CJinxedCamera;
extern const void* lbl_802A6388;

extern "C" {
void* Camera__6CLevelCFi(void* level, int index);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void link__t8safe_ptr1Z6CActorP6CActor(void* safePtr, void* actor);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* safePtr);

void* GetBlendedCamera__13CPlayerObjectFv(void* player) {
    char* p = (char*)player;
    char* safePtr = p + 0x864;
    if (*(int*)(safePtr + 8) == 0) {
        void* cam = Camera__6CLevelCFi(*(void**)(p + 0x58), 0);
        void* target;
        if (cam != 0) {
            char* vtable = *(char**)((char*)cam + 0x260);
            short offset = *(short*)(vtable + 8);
            typedef void* (*GetTI)(void*);
            GetTI getTI = *(GetTI*)(vtable + 0xC);
            void* ti = getTI((char*)cam + offset);
            const void* targetType = &m_dynamic_cast_info__13CJinxedCamera;
            int isType = (targetType == ti) ||
                (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0);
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

    void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(p + 0x864);
    if (actor != 0) {
        char* vtable = *(char**)((char*)actor + 0x260);
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)actor + offset);
        const void* targetType = &lbl_802A6388;
        int isType = (targetType == ti) ||
            (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0);
        if (isType != 0) {
            return actor;
        }
    }
    return 0;
}
}
