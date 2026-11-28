// Vexx (GJXP51) - Span Area 1: fn_8019f37c
// Address: 0x8019F37C - 0x8019F724 (size 0x3A8)

extern "C" {
void fn_8019D5DC(void*);
int fn_8019E9F4(void*);
void* Player__6CLevelCFi(void*, int);
void fn_8024EC04(void*);
void SetRendered__6CActorFi(void*, int);
void fn_8019EC60(void*, void*);
void* fn_8019ECF0(void*, void*);
extern void* _g_JinxedGame;
void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void fn_80043B9C(void*, void*, void*, int, int, int, int);
void fn_8019F818(void*, int);
void fn_8019F724(void*);
void fn_8019FBC0(void*);
void fn_802256C0(void*);

extern void* lbl_802A7B68;

void fn_8019F37C(void* self, float dt) {
    fn_8019D5DC(self);

    int r23 = fn_8019E9F4(self);
    int count = *(int*)((char*)self + 684) + 1;

    for (int i = 0; i < count; i++) {
        void* player = Player__6CLevelCFi(*(void**)((char*)self + 88), i);
        int r27 = *(int*)((char*)player + 1468);

        if (r23 == 0) {
            char* vtbl = *(char**)((char*)self + 608);
            char* adj = (char*)self + *(short*)(vtbl + 792);
            int cond = (*(int (**)(void*, void*))(vtbl + 796))(adj, player);

            void* p512 = *(void**)((char*)player + 512);
            float h = p512 ? *(float*)((char*)p512 + 4) : 0.0f;

            if (cond != 0 && h > 0.0f) {
                float* timers = (float*)((char*)self + 952);
                if (timers[r27] < 0.0f) {
                    void* r3_648 = *(void**)((char*)player + 648);
                    if (r3_648 != 0) {
                        unsigned int* list = (unsigned int*)((char*)r3_648 + 688);
                        if (list[2] > list[1]) {
                            fn_8024EC04((char*)r3_648 + 688);
                        }
                    }

                    if (player == *(void**)((char*)self + 856)) {
                        SetRendered__6CActorFi(*(void**)((char*)self + 860), 0);
                    }
                    timers[r27] = 0.0f;
                }

                timers[r27] += dt;
                if (timers[r27] >= 3.0f) {
                    if (player == *(void**)((char*)self + 856)) {
                        SetRendered__6CActorFi(*(void**)((char*)self + 860), 1);
                    }
                    timers[r27] = -1.0f;

                    char* vtbl2 = *(char**)((char*)self + 608);
                    char* adj2 = (char*)self + *(short*)(vtbl2 + 848);
                    (*(void (**)(void*, void*))(vtbl2 + 852))(adj2, player);

                    fn_8019EC60(self, player);
                    void* r29 = fn_8019ECF0(self, player);

                    void* game = *(void**)&_g_JinxedGame;
                    void* histories = *(void**)((char*)game + 176);
                    void* item = FindHistoryItem__10CHistoriesCFPCcUs(histories, "", (unsigned short)(r27 + 30));
                    fn_80043B9C(game, item, r29, 0, 0, 1, 0);
                }
            } else {
                ((float*)((char*)self + 952))[r27] = -1.0f;
            }
        } else {
            ((float*)((char*)self + 952))[r27] = -1.0f;
        }
    }

    if (r23 == 0) {
        if (*(int*)((char*)self + 924) != 0) {
            if (*(int*)((char*)self + 972) < *(int*)((char*)self + 936)) {
                *(float*)((char*)self + 976) += dt;
                while (*(int*)((char*)self + 972) < *(int*)((char*)self + 936) && *(float*)((char*)self + 976) >= *(float*)((char*)self + 940)) {
                    *(float*)((char*)self + 976) -= *(float*)((char*)self + 940);
                    fn_8019F818(self, 0);
                }
            }
        } else {
            if (*(int*)((char*)self + 972) < *(int*)((char*)self + 928)) {
                for (int j = 0; j < *(int*)((char*)self + 932); j++) {
                    fn_8019F818(self, 0);
                }
            }
        }

        fn_8019F724(self);
        fn_8019FBC0(self);
    } else {
        if (*(int*)((char*)self + 980) == 0) {
            *(int*)((char*)self + 980) = 1;
            void* level = *(void**)((char*)self + 88);
            void* node = *(void**)((char*)level + 172);
            void* actorNode = 0;
            if (*(void**)((char*)node + 8) != 0) {
                actorNode = *(void**)node;
            }

            void* curr = actorNode;
            while (curr != 0) {
                if ((*(unsigned int*)((char*)curr + 52) & 512) != 0) {
                    if (*(int*)((char*)self + 1032) != 0) {
                        char* vtbl = *(char**)((char*)curr + 608);
                        char* adj = (char*)curr + *(short*)(vtbl + 104);
                        (*(void (**)(void*, int, void*, void*))(vtbl + 108))(adj, 6, curr, lbl_802A7B68);
                    }
                }
                fn_802256C0(&curr);
            }
        }
    }
}
}
