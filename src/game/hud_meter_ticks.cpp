extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80289D44[];
extern const void* m_dynamic_cast_info__8CGameHUD;
extern const char lbl_8027512C[];

void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);
int FollowBehavior__13CJinxedCameraCFv(void*);
void FirstActorByName__10CActorTreeCFPCc(void*, void*, const char*, ...);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, void*);
void LogWarning__5CGameFPCce(void*, const char*, ...);
void SetHudProxy__8CGameHUDFP6CActor(void*, void*);

static inline void* castHud(void* hud) {
    if (hud != 0) {
        int isType = 0;
        char* vtable = *(char**)((char*)hud + 0x260);
        short offset = *(short*)(vtable + 8);
        typedef void* (*GetTI)(void*);
        GetTI getTI = *(GetTI*)(vtable + 0xC);
        void* ti = getTI((char*)hud + offset);
        const void* targetType = &m_dynamic_cast_info__8CGameHUD;
        if (targetType == ti || (ti != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(targetType, *(void**)ti) != 0)) {
            isType = 1;
        }
        if (isType) return hud;
    }
    return 0;
}

struct Vec { int a; void** b; void** e; };
static inline int vsize(Vec* v) { return v->e - v->b; }
static inline void* vat(Vec* v, int i) { return v->b[i]; }
struct VecM { int a; void** b; void** e;
  int size() { return e - b; }
  void*& operator[](int i) { return b[i]; } };
void TurnOn__9CHudProxyFv(void* thisPtr) {
    char* self = (char*)thisPtr;
    void* found = 0;
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, 0);

    void* game = _g_JinxedGame;
    int count = ((VecM*)((char*)game + 8))->size();

    for (int i = count - 1; found == 0 && i >= 0; i--) {
        void* actor = (*(VecM*)((char*)game + 8))[i];
        if (actor != 0) {
            if ((FollowBehavior__13CJinxedCameraCFv(actor) & 1) != 0) {
                void* resultSafePtr[2];
                void* tree = *(void**)((char*)actor + 0xAC);
                FirstActorByName__10CActorTreeCFPCc(resultSafePtr, tree, lbl_80289D44);
                void* h = castHud(resultSafePtr[0]);
                found = h;
            }
        }
    }

    if (found == 0) {
        LogWarning__5CGameFPCce(game, lbl_8027512C);
    } else {
        SetHudProxy__8CGameHUDFP6CActor(found, thisPtr);
        link__t8safe_ptr1Z6CActorP6CActor(self + 0x268, found);
    }
}
}
