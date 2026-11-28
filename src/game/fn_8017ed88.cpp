// Vexx (GJXP51) - Span Area 1: fn_8017ed88
// Address: 0x8017ED88 - 0x8017F180 (size 0x3F8)

extern "C" {
int empty__Q25x_std_list(void*);
void begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*, void*);
void SetThickness__4CFogPc(void*, void*);
void erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(void*, void*, void*);
int fn_8019826C(void*);
extern void* _g_JinxedGame;
void fn_80043B9C(void*, void*, int, int, int, int, int);
void* __rf__17safe_ptrCFv(void*);
void fn_8017A820(void*, int);
extern void* lbl_80309C0C;
extern const char* lbl_8027A75C;
extern const char* lbl_80273BF4;
extern const char* lbl_8027A774;
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
int fn_80043CC8(void*, void*);

void fn_8017ED88(void* self, float dt) {
    void* list2756 = (char*)self + 2756;
    int isNotEmpty = empty__Q25x_std_list(list2756) ^ 1;

    if (isNotEmpty != 0) {
        void* it[2];
        begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(it, list2756);
        void* end[2];
        SetThickness__4CFogPc(end, list2756);

        while (it[0] != end[0]) {
            void* node = it[0];
            if (*(void**)((char*)node + 16) == 0) {
                void* next[2];
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(next, list2756, &node);
            }
            it[0] = *(void**)it[0];
        }

        if (*(void**)((char*)self + 3376) == 0 && fn_8019826C(self) != 0) {
            *(float*)((char*)self + 2784) += *(float*)((char*)self + 1304);
            *(float*)((char*)self + 2780) = 0.0f;
        } else {
            *(float*)((char*)self + 2780) += dt;
            if (*(float*)((char*)self + 2780) > *(float*)((char*)self + 1300)) {
                float v = *(float*)((char*)self + 2784) - *(float*)((char*)self + 1308);
                *(float*)((char*)self + 2784) = (v < 0.0f) ? 0.0f : v;
                *(float*)((char*)self + 2780) = 0.0f;
            }
        }

        float f13 = *(float*)((char*)self + 2784) / *(float*)((char*)self + 1296);
        int val = (int)((1.0f - f13) * 100.0f);
        void* game = *(void**)&_g_JinxedGame;
        fn_80043B9C(game, *(void**)((char*)self + 2804), val, 0, 0, 1, 0);

        if (*(float*)((char*)self + 2784) > *(float*)((char*)self + 1312)) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 608);
            (*(void (**)(void*, int))(vtbl + 612))(adj, 161);
        }

        int cond = 0;
        if (*(float*)((char*)self + 2784) <= *(float*)((char*)self + 1296)) {
            if (empty__Q25x_std_list(list2756) == 0) {
                void* p512 = *(void**)((char*)self + 512);
                if (p512 == 0 || *(float*)((char*)p512 + 4) <= 0.0f) {
                    cond = 1;
                }
            }
        }

        if (cond == 0) {
            fn_80043B9C(*(void**)&_g_JinxedGame, *(void**)((char*)self + 2804), -10, 0, 0, 1, 0);

            void* it2[2];
            begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(it2, list2756);
            void* end2[2];
            SetThickness__4CFogPc(end2, list2756);

            while (it2[0] != end2[0]) {
                void* obj = __rf__17safe_ptrCFv((char*)it2[0] + 8);
                char* vtbl = *(char**)((char*)obj + 608);
                char* adj = (char*)obj + *(short*)(vtbl + 432);
                (*(void (**)(void*, void*, int, int, int))(vtbl + 436))(adj, self, 6, 0, 0);

                void* next2[2];
                void* node2 = it2[0];
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(next2, list2756, &node2);
                it2[0] = *(void**)it2[0];
            }

            void* p512_2 = *(void**)((char*)self + 512);
            if (p512_2 != 0 && *(float*)((char*)p512_2 + 4) > 0.0f) {
                if (*(int*)((char*)self + 2124) != 0) {
                    char* vtbl = *(char**)((char*)self + 608);
                    char* adj = (char*)self + *(short*)(vtbl + 608);
                    (*(void (**)(void*, int))(vtbl + 612))(adj, 162);
                } else {
                    fn_8017A820(self, 1);
                }
            }
        }

        *(int*)((char*)self + 2776) = 1;
        void* debugI = &lbl_80309C0C;
        CDebugI_PrintToScreen_802269B0(debugI, lbl_8027A75C, 10.0f, 320.0f, *(float*)((char*)self + 2784));

        void* gm = *(void**)&_g_JinxedGame;
        void* histories = *(void**)((char*)gm + 176);
        void* histItem = FindHistoryItem__10CHistoriesCFPCcUs(histories, lbl_80273BF4, 66);
        int hRes = fn_80043CC8(gm, histItem);
        CDebugI_PrintToScreen_802269B0(debugI, lbl_8027A774, 10.0f, 350.0f, hRes);
    } else {
        if (*(int*)((char*)self + 2776) != 0) {
            void* game = *(void**)&_g_JinxedGame;
            fn_80043B9C(game, *(void**)((char*)self + 2804), -10, 0, 0, 1, 0);
        }
        *(int*)((char*)self + 2776) = isNotEmpty;
    }
}
}
