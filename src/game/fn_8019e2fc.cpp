// Vexx (GJXP51) - Span Area 1: fn_8019e2fc
// Address: 0x8019E2FC - 0x8019E5BC (size 0x2C0)
// Symbol: fn_8019E2FC (fn_8019E2FC)

extern "C" {
    extern char* _g_JinxedGame;
    extern void* lbl_802A7B64;
    extern void* __vt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_;
    extern const char lbl_80273C84[];
    extern const float lbl_8027D8D8;
    extern const float lbl_8027D8DC;

    void fn_8019D8D8(void*);
    void SetRendered__6CActorFi(void*, int);
    void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
    void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, void*, int, int, int, int, int);
    void* GetMiniGameAI__13CPlayerObjectCFv(void*);
    void* __nw__FUi(unsigned int);
    void __ct__Q28MiniGame17CJinxedMiniGameAIFUi(void*, int);
    void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
    void fn_801936B4(void*, void*);
}

struct SlotArr {
    void* v[4];
};

struct ActorCheck {
    inline bool IsDead() {
        char* p = *(char**)((char*)this + 512);
        return (p == 0 || *(float*)(p + 4) <= lbl_8027D8DC);
    }
};

extern "C" void fn_8019E2FC(void* unused, char* self) {
    volatile unsigned char saved[1];
    fn_8019D8D8(self);

    void* r30 = *(void**)(self + 672);
    void* r31 = *(void**)(self + 668);
    SetRendered__6CActorFi(*(void**)(self + 860), 0);

    if (r30 == *(void**)(self + 856)) {
        char* jinxed = _g_JinxedGame;
        void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), lbl_80273C84, 21);
        SetHistoryItem__5CGameFUiiiiiP6CLevel(jinxed, h, 0, 0, 0, 1, 0);

        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 104;
        char* adj = self + *(short*)desc;
        (*(void (**)(void*, int, void*, void*))(desc + 4))(adj, 6, self, lbl_802A7B64);
    }

    ActorCheck* r856 = *(ActorCheck**)(self + 856);
    if (r31 == r856) {
        int r8 = 0;
        int r10 = 0;
        if (*(float*)(self + 664) > lbl_8027D8D8 || r856->IsDead()) {
            r10 = 1;
        }
        if (r10 != 0 && *(int*)(self + 676) <= 2) {
            r8 = 1;
        }

        if (r8 != 0) {
            char* jinxed = _g_JinxedGame;
            void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), lbl_80273C84, 28);
            SetHistoryItem__5CGameFUiiiiiP6CLevel(jinxed, h, 1, 0, 0, 1, 0);
        } else {
            char* jinxed = _g_JinxedGame;
            void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), lbl_80273C84, 29);
            SetHistoryItem__5CGameFUiiiiiP6CLevel(jinxed, h, 1, 0, 0, 1, 0);
        }
    } else {
        if (!r856->IsDead()) {
            char* jinxed = _g_JinxedGame;
            void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), lbl_80273C84, 29);
            SetHistoryItem__5CGameFUiiiiiP6CLevel(jinxed, h, 1, 0, 0, 1, 0);
        }
    }

    int count = *(int*)(self + 676);
    if (count > 0) {
        void* empty = 0;
        char** acts = (char**)(self + 788);
        int n = count;
        do {
            char* act = *acts++;
            void* r29 = GetMiniGameAI__13CPlayerObjectCFv(act);
            char* spawned = (char*)__nw__FUi(752);
            __ct__Q28MiniGame17CJinxedMiniGameAIFUi(spawned, 1);
            void* level = *(void**)(self + 88);
            *(void**)(spawned + 608) = &__vt__Q28MiniGame98CTakeAwayUserControlAI_Q28MiniGame25WaitForRoundStartBehavior_Q28MiniGame22DefaultOnReleasePolicy_;
            char* vtbl = (char*)(unsigned long)*(unsigned char*)(spawned + 745);
            saved[0] = (unsigned char)(unsigned long)vtbl;
            *(void**)(spawned + 616) = act;
            SpawnActor__6CLevelFP6CActorP6CActor(level, spawned, 0);

            vtbl = *(char**)(spawned + 608);
            char* desc = vtbl + 792;
            char* adj = spawned + *(short*)desc;
            (*(void (**)(void*))(desc + 4))(adj);

            fn_801936B4(act, spawned);

            if (r29 != 0) {
                int idx = *(int*)(act + 1468);
                char* vtbl2 = *(char**)((char*)r29 + 608);
                char* desc2 = vtbl2 + 440;
                char* adj2 = (char*)r29 + *(short*)desc2;
                (*(void (**)(void*))(desc2 + 4))(adj2);

                ((SlotArr*)(self + 836))->v[idx] = empty;
            }
        } while (--n != 0);
    }
}
