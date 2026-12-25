// Vexx (GJXP51) - Span Area 2: fn_801ab47c
// Address: 0x801AB47C - 0x801AB574 (size 0xF8)
// Symbol: CanGoToFirstPerson__13CJinxedCameraFv (CanGoToFirstPerson__13CJinxedCameraFv)

extern "C" {
extern char m_dynamic_cast_info__13CPlayerObject[];
int FollowBehavior__13CJinxedCameraCFv(void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void* info, void* base);

int CanGoToFirstPerson__13CJinxedCameraFv(void* thisPtr) {
    char* p = (char*)thisPtr;
    int ret = 0;
    int has;
    char* safe;
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(p + 0x58)) & 0x10) != 0) {
        goto end;
    }
    has = (*(int*)(p + 0x718) != 0);
    if (has) {
        goto end;
    }
    safe = p + 0x6F8;
    if (__opP6CActor__Ct8safe_ptr1Z6CActor(safe) == 0) {
        goto end;
    }
    if ((*(unsigned int*)(p + 0x584) | *(unsigned int*)(p + 0x588)) != 0) {
        goto end;
    }
    {
        void* actor = __opP6CActor__Ct8safe_ptr1Z6CActor(safe);
        void* valid;
        if (actor != 0) {
            int isType = 0;
            char* vtable = *(char**)((char*)actor + 0x260);
            short offset = *(short*)(vtable + 8);
            typedef char* (*GetInfo)(void*);
            GetInfo getInfo = *(GetInfo*)(vtable + 0xC);
            char* info = getInfo((char*)actor + offset);
            char* dci = &m_dynamic_cast_info__13CPlayerObject[0];
            if (dci == info) {
                isType = 1;
            } else if (info != 0) {
                if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(dci, *(void**)info) != 0) {
                    isType = 1;
                }
            }
            if (!isType) {
                valid = 0;
            } else {
                valid = actor;
            }
        } else {
            valid = 0;
        }
        if (valid != 0) {
            ret = 1;
        }
    }
end:
    return ret;
}
}
