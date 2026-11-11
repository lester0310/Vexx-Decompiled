extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80289D44[];
extern const void* lbl_802A79F0;
extern const char lbl_8027512C[];

void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
void FirstActorByName__10CActorTreeCFPCc(void*, void*, const char*, ...);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void fn_8015A23C(void*, void*);

void fn_8015A394(void* thisPtr) {
    char* self = (char*)thisPtr;
    void* found = 0;
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, 0);

    void* game = _g_JinxedGame;
    char* vec = (char*)game + 8;
    int end = *(int*)(vec + 8);
    int begin = *(int*)(vec + 4);
    int count = (end - begin) >> 2;

    for (int i = count - 1; i >= 0; i--) {
        void* actor = ((void**)begin)[i];
        if (actor != 0) {
            if ((FollowBehavior__13CJinxedCameraCFv(actor) & 1) != 0) {
                void* resultSafePtr[2];
                void* tree = *(void**)((char*)actor + 0xAC);
                FirstActorByName__10CActorTreeCFPCc(resultSafePtr, tree, lbl_80289D44);
                void* hud = resultSafePtr[0];
                if (hud != 0) {
                    int isType = 0;
                    char* vtable = *(char**)((char*)hud + 0x260);
                    short offset = *(short*)(vtable + 8);
                    typedef void* (*GetTI)(void*);
                    GetTI getTI = *(GetTI*)(vtable + 0xC);
                    void* ti = getTI((char*)hud + offset);
                    const void* targetType = &lbl_802A79F0;
                    if (targetType == ti) {
                        isType = 1;
                    } else if (ti != 0) {
                        void* base = *(void**)ti;
                        if (dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, base) != 0) {
                            isType = 1;
                        }
                    }
                    if (!isType) {
                        hud = 0;
                    }
                }
                found = hud;
            }
        }
        if (found != 0) {
            break;
        }
    }

    if (found == 0) {
        LogWarning__5CGameFPCce(game, lbl_8027512C);
    } else {
        fn_8015A23C(found, thisPtr);
        link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, found);
    }
}
}
