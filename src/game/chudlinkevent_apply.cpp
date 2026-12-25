extern "C" {
extern char* _g_JinxedGame;
extern char m_dynamic_cast_info__8CGameHUD;
extern const char lbl_80289D44[];
extern const char lbl_8027688C[];
extern const char lbl_8027689C[];
extern const char lbl_802768A8[];
extern const char lbl_802768B8[];
extern const char lbl_802768C8[];

void FirstActorByName__10CActorTreeCFPCc(void** out, void* tree, const char* name, ...);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const void* target, const void* base);
void* fn_801591F0(void* mgr, void* level);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(void* sp);
void NarrateLink__5CGameFP6CActorPCce(void* game, void* actor, const char* msg, ...);
void ShowLetterBoxBars__8CGameHUDFPCc(void* hud, int arg);
void DismissCounters__8CGameHUDFv(void* hud, int arg);
void HideLetterBoxBars__8CGameHUD(void* hud);
}

static inline void* DynamicCastHud(char* actor) {
    void* target;
    if (actor != 0) {
        typedef const void* (*InfoFn)(void*);
        char* vt = *(char**)(actor + 0x260);
        const void* info = ((InfoFn)*(void**)(vt + 0x0C))(actor + *(short*)(vt + 0x08));
        const void* tt = &m_dynamic_cast_info__8CGameHUD;
        int ok = (tt == info) ||
            (info != 0 &&
             dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
                 tt, *(const void* const*)info) != 0);
        if (ok == 0) {
            target = 0;
        } else {
            target = actor;
        }
    } else {
        target = 0;
    }
    return target;
}

extern "C" void Apply__13CHudLinkEventPvN21(char* self, void* a1, void* a2, char* target) {
    (void)a1;
    (void)a2;
    char* level = *(char**)(target + 0x58);
    void* found;
    FirstActorByName__10CActorTreeCFPCc(&found, *(void**)(level + 0xAC), lbl_80289D44);

    void* hud = DynamicCastHud((char*)found);
    char* game = _g_JinxedGame;
    if (hud == 0) {
        do {
            hud = fn_801591F0(*(void**)(game + 0x1D4), level);
            if (hud == 0) {
                return;
            }
        } while (0);
    }

    char* actor = (char*)__opP6CActor__Ct8safe_ptr1Z6CActor(level + 0x3C0);
    typedef void (*VFn4)(void*, int, void*, const char*);

    if (*(unsigned int*)(self + 0x2C) & 1) {
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_8027688C);
        ShowLetterBoxBars__8CGameHUDFPCc(hud, *(int*)(self + 0x30));
        DismissCounters__8CGameHUDFv(hud, 0);
        if (actor != 0) {
            char* vt = *(char**)(actor + 0x260);
            ((VFn4)*(void**)(vt + 0x6C))(actor + *(short*)(vt + 0x68), 6, 0, lbl_8027689C);
        }
    }

    if (*(unsigned int*)(self + 0x2C) & 2) {
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_802768A8);
        HideLetterBoxBars__8CGameHUD(hud);
        if (actor != 0) {
            char* vt = *(char**)(actor + 0x260);
            ((VFn4)*(void**)(vt + 0x6C))(actor + *(short*)(vt + 0x68), 6, 0, lbl_802768B8);
        }
    }

    if (*(unsigned int*)(self + 0x2C) & 4) {
        NarrateLink__5CGameFP6CActorPCce(game, target, lbl_802768C8);
        DismissCounters__8CGameHUDFv(hud, 0);
    }
}
