// Vexx (GJXP51) - Span Area 1: fn_80162cdc
// Address: 0x80162CDC - 0x80162F40 (size 0x264)
// Symbol: fn_80162CDC

extern "C" {
extern void* lbl_802A7D00;
extern void* lbl_802A7A0C;
extern void* _g_Game;
extern const char lbl_802769E0[]; // "Command event with empty source finger"

void* __opP6CActor__Ct8safe_ptr1Z6CActor(void*);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void*, void*);
void fn_801CE08C(void*, void*);
void fn_8019BC60(void*, void*);
void fn_8019BCE4(void*, void*);
void LogWarning__5CGameFPCce(void*, const char*, ...);

static inline bool IsInstanceOf(void* actor, void* targetType) {
    if (actor == 0) return false;
    char* vtbl = *(char**)((char*)actor + 608);
    short adj = *(short*)(vtbl + 8);
    void* (*getInfo)(void*) = *(void* (**)(void*))(vtbl + 12);
    void* info = getInfo((char*)actor + adj);
    if (info == targetType) return true;
    if (info == 0) return false;
    return dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
        targetType, *(void**)info
    ) != 0;
}

void fn_80162CDC(char* arg1, int a2, char* r5, char* r6) {
    int type = *(int*)(arg1 + 44);
    if (type == 0) {
        char* target = *(char**)(r5 + 520);
        char* actor = 0;
        if (target != 0) {
            actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(target + 36);
        }
        if (actor == 0) {
            LogWarning__5CGameFPCce(_g_Game, lbl_802769E0);
            return;
        }

        char* pos = actor + 72;
        if (IsInstanceOf(r6, &lbl_802A7D00)) {
            fn_801CE08C(r6, pos);
        } else if (IsInstanceOf(r6, &lbl_802A7A0C)) {
            fn_8019BC60(r6, r5);
        }
    } else if (type == 1) {
        char* pos = arg1 + 52;
        if (IsInstanceOf(r6, &lbl_802A7D00)) {
            fn_801CE08C(r6, pos);
        } else if (IsInstanceOf(r6, &lbl_802A7A0C)) {
            fn_8019BCE4(r6, pos);
        }
    }
}
}
