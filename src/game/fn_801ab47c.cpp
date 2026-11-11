extern "C" {
extern void* lbl_802A7A0C;
int FollowBehavior__13CJinxedCameraCFv(void*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);

int fn_801AB47C(void* thisPtr) {
    int ret = 0;
    char* p = (char*)thisPtr;
    if ((FollowBehavior__13CJinxedCameraCFv(*(void**)(p + 0x58)) & 0x10) == 0) {
        bool has718 = *(int*)(p + 0x718) != 0;
        if (!has718) {
            void* safeActor = p + 0x6F8;
            if (__opP6CActor__Ct8safe_ptr1Z6CActor(safeActor) != 0) {
                if ((*(unsigned int*)(p + 0x584) | *(unsigned int*)(p + 0x588)) == 0) {
                    thisPtr = __opP6CActor__Ct8safe_ptr1Z6CActor(safeActor);
                    void* res = 0;
                    if (thisPtr != 0) {
                        char* vtable = *(char**)((char*)thisPtr + 0x260);
                        int isType = 0;
                        short offset = *(short*)(vtable + 8);
                        typedef void* (*GetTI)(void*);
                        GetTI getTI = *(GetTI*)(vtable + 0xC);
                        void* ti = getTI((char*)thisPtr + offset);
                        if (&lbl_802A7A0C == ti) {
                            isType = 1;
                        } else if (ti != 0) {
                            void* base = *(void**)ti;
                            if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7A0C, base) != 0) {
                                isType = 1;
                            }
                        }
                        if (isType) {
                            res = thisPtr;
                        }
                    }
                    if (res != 0) {
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}
}
