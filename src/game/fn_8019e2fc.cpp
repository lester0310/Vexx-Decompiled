// Vexx (GJXP51) - Span Area 1: fn_8019e2fc
// Address: 0x8019E2FC - 0x8019E5BC (size 0x2C0)
// Symbol: fn_8019E2FC (fn_8019E2FC)

extern "C" {
    extern void* _g_JinxedGame;
    extern void* lbl_802A7B64;
    extern void* lbl_802B61D8;

    void fn_8019D8D8(void*);
    void SetRendered__6CActorFi(void*, int);
    void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
    void fn_80043B9C(void*, void*, int, int, int, int, int);
    void* fn_80198314(void*);
    void* __nw__FUi(unsigned int);
    void fn_801F06D0(void*, int);
    void SpawnActor__6CLevelFP6CActorP6CActor(void*, void*, void*);
    void fn_801936B4(void*, void*);
}

extern "C" void fn_8019E2FC(void* unused, char* self) {
    fn_8019D8D8(self);
    SetRendered__6CActorFi(*(void**)(self + 860), 0);

    void* r30 = *(void**)(self + 672);
    void* r31 = *(void**)(self + 668);
    void* r856 = *(void**)(self + 856);

    if (r30 == r856) {
        char* jinxed = *(char**)_g_JinxedGame;
        void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), "$\\Data\\History\\Multiplayer.hst", 21);
        fn_80043B9C(jinxed, h, 0, 0, 0, 1, 0);

        char* vtbl = *(char**)(self + 608);
        char* desc = vtbl + 104;
        char* adj = self + *(short*)desc;
        (*(void (**)(void*, int, void*, void*))(desc + 4))(adj, 6, self, lbl_802A7B64);
    }

    if (r31 == r856) {
        int r8 = 0;
        int r10 = 0;
        if (*(float*)(self + 664) > 30.0f) {
            r10 = 1;
        } else {
            char* p512 = *(char**)((char*)r856 + 512);
            if (!p512 || *(float*)(p512 + 4) <= 0.0f) {
                r10 = 1;
            }
        }
        if (r10 != 0 && *(int*)(self + 676) <= 2) {
            r8 = 1;
        }

        char* jinxed = *(char**)_g_JinxedGame;
        unsigned short code = (r8 != 0) ? 28 : 29;
        void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), "$\\Data\\History\\Multiplayer.hst", code);
        fn_80043B9C(jinxed, h, 1, 0, 0, 1, 0);
    } else {
        char* p512 = *(char**)((char*)r856 + 512);
        if (p512 && *(float*)(p512 + 4) > 0.0f) {
            char* jinxed = *(char**)_g_JinxedGame;
            void* h = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), "$\\Data\\History\\Multiplayer.hst", 29);
            fn_80043B9C(jinxed, h, 1, 0, 0, 1, 0);
        }
    }

    int count = *(int*)(self + 676);
    if (count > 0) {
        for (int i = 0; i < count; ++i) {
            char* act = *(char**)(self + 788 + i * 4);
            void* r29 = fn_80198314(act);
            char* spawned = (char*)__nw__FUi(752);
            fn_801F06D0(spawned, 1);
            *(void**)(spawned + 608) = &lbl_802B61D8;
            *(void**)(spawned + 616) = act;
            SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(self + 88), spawned, 0);

            char* vtbl = *(char**)(spawned + 608);
            char* desc = vtbl + 792;
            char* adj = spawned + *(short*)desc;
            (*(void (**)(void*))(desc + 4))(adj);

            fn_801936B4(act, spawned);

            if (r29 != 0) {
                char* vtbl2 = *(char**)((char*)r29 + 608);
                char* desc2 = vtbl2 + 440;
                char* adj2 = (char*)r29 + *(short*)desc2;
                (*(void (**)(void*))(desc2 + 4))(adj2);

                int idx = *(int*)(act + 1468);
                *(void**)(self + 836 + idx * 4) = self;
            }
        }
    }
}
