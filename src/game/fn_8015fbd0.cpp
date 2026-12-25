extern const void* m_dynamic_cast_info__9CCreature;

extern "C" {
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void* Player__6CLevelCFi(void* level, int index);
void* AddAssociatesIntermediate(void* player);
void link__t8safe_ptr1Z6CActorP6CActor(void* safePtr, void* actor);

int fn_8015FBD0(void* a1, void* a2, void* a3, void* a4) {
    int res = 0;
    void* actor = a4;
    if (actor != 0) {
        char* vtable = *(char**)((char*)actor + 0x260);
        int isType = 0;
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)actor + offset);
        const void* targetType = &m_dynamic_cast_info__9CCreature;
        if (targetType == ti) {
            isType = 1;
        } else if (ti != 0) {
            void* base = *(void**)ti;
            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, base) != 0) {
                isType = 1;
            }
        }
        if (!isType) {
            actor = 0;
        }
    } else {
        actor = 0;
    }
    if (actor != 0) {
        void* level = *(void**)((char*)a3 + 0x58);
        void* player = Player__6CLevelCFi(level, 0);
        if (player != 0) {
            void* assoc = AddAssociatesIntermediate(player);
            link__t8safe_ptr1Z6CActorP6CActor((char*)assoc + 0x24, actor);
        }
        res = 1;
    }
    return res;
}
}
