// Vexx (GJXP51) - Span Area 1: fn_8019f37c
// Address: 0x8019F37C - 0x8019F724 (size 0x3A8)
// Suggested PS2 name: MiniGame::CRingsGameReferee::Update (high confidence)

extern "C" {
void Update__Q28MiniGame16CMiniGameRefereeFf(void*, float);
int fn_8019E9F4(void*);
void* Player__6CLevelCFi(void*, int);
void fn_8024EC04(void*);
void SetRendered__6CActorFi(void*, int);
void fn_8019EC60(void*, void*);
void* fn_8019ECF0(void*, void*);
extern void* _g_JinxedGame;
void* FindHistoryItem__10CHistoriesCFPCcUs(void*, const char*, unsigned short);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(void*, void*, void*, int, int, int, int);
void SpawnRing__Q28MiniGame17CRingsGameRefereeFP6CActor(void*, int);
void CheckOutOfBoundRings__Q28MiniGame17CRingsGameRefereeFv(void*);
void CalculateRingsClosestToPlayers__Q28MiniGame17CRingsGameRefereeFv(void*);
void fn_802256C0(void*);

extern void* lbl_802A7B68;
extern const char lbl_80273C84[];
extern const float lbl_8027DBA8;
extern const float lbl_8027D730;
extern const float lbl_8027DBAC;
}

static inline int IsDead(char* player, float zero) {
    char* p = *(char**)(player + 512);
    return p == 0 || *(float*)(p + 4) <= zero;
}

struct TimerArr {
    float v[4];
};

static inline float* Timers(char* self) {
    return (float*)(self + 952);
}

static inline int HasPtr(char* p) {
    return p != 0;
}

static inline bool HasFlag(char* a) {
    unsigned int m = 512;
    return (*(unsigned int*)(a + 52) & m) != 0;
}

static inline char* First(char* tree) {
    char* p = 0;
    if (*(void**)(tree + 8) != 0) {
        p = *(char**)tree;
    }
    return p;
}

static inline void Next(char** it) {
    fn_802256C0(it);
}

extern "C" void Update__Q28MiniGame17CRingsGameRefereeFf(char* self, float dt) {
    Update__Q28MiniGame16CMiniGameRefereeFf(self, dt);

    int over = fn_8019E9F4(self);
    int count = *(int*)(self + 684) + 1;

    for (int i = 0; i < count; i++) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), i);
        int slot = *(int*)(player + 1468);
        float zero = lbl_8027DBA8;
        float limit = lbl_8027D730;
        float off = lbl_8027DBAC;

        if (over == 0) {
            char* vtbl = *(char**)(self + 608);
            if ((*(int (**)(void*, void*))(vtbl + 796))(self + *(short*)(vtbl + 792), player) != 0 &&
                !IsDead(player, zero)) {
                float& cur = Timers(self)[slot];
                do {} while (0);
                TimerArr* t = (TimerArr*)(self + 952);
                if (cur < zero) {
                    char* p648 = *(char**)(player + 648);
                    if (HasPtr(p648)) {
                        unsigned int* list = (unsigned int*)(p648 + 688);
                        if (list[2] > list[1]) {
                            fn_8024EC04(list);
                        }
                    }
                    if (player == *(char**)(self + 856)) {
                        SetRendered__6CActorFi(*(void**)(self + 860), 0);
                    }
                    t->v[slot] = zero;
                }

                t->v[slot] += dt;
                if (t->v[slot] >= limit) {
                    if (player == *(char**)(self + 856)) {
                        SetRendered__6CActorFi(*(void**)(self + 860), 1);
                    }
                    t->v[slot] = off;

                    char* vtbl2 = *(char**)(self + 608);
                    (*(void (**)(void*, void*))(vtbl2 + 852))(self + *(short*)(vtbl2 + 848), player);

                    fn_8019EC60(self, player);
                    void* who = fn_8019ECF0(self, player);

                    char* game = (char*)_g_JinxedGame;
                    const char* name = lbl_80273C84;
                    void* item = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(game + 176), name,
                                                                     (unsigned short)(slot + 30));
                    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, item, who, 0, 0, 1, 0);
                }
                continue;
            }
        }
        Timers(self)[slot] = off;
    }

    if (over == 0) {
        if (*(int*)(self + 924) != 0) {
            if (*(int*)(self + 972) < *(int*)(self + 936)) {
                // Single-pass loops raise dt's global-alloc weight so it gets f31 (cf. fn_8019d5dc).
                do {
                    do {
                        do {
                            *(float*)(self + 976) += dt;
                            if (*(float*)(self + 976) >= *(float*)(self + 940)) {
                                do {
                                    *(float*)(self + 976) -= *(float*)(self + 940);
                                    SpawnRing__Q28MiniGame17CRingsGameRefereeFP6CActor(self, 0);
                                } while (*(int*)(self + 972) < *(int*)(self + 936) &&
                                         *(float*)(self + 976) >= *(float*)(self + 940));
                            }
                        } while (0);
                    } while (0);
                } while (0);
            }
        } else {
            if (*(int*)(self + 972) < *(int*)(self + 928)) {
                for (int j = 0; j < *(int*)(self + 932); j++) {
                    SpawnRing__Q28MiniGame17CRingsGameRefereeFP6CActor(self, 0);
                }
            }
        }
        CheckOutOfBoundRings__Q28MiniGame17CRingsGameRefereeFv(self);
        CalculateRingsClosestToPlayers__Q28MiniGame17CRingsGameRefereeFv(self);
    } else if (*(int*)(self + 980) == 0) {
        *(int*)(self + 980) = 1;
        char* tree = *(char**)(*(char**)(self + 88) + 172);
        char* curr = First(tree);
        char** it = &curr;
        goto test;
    body:
        {
            if (HasFlag(curr)) {
                if (*(int*)(self + 1032) != 0) {
                    char* vtbl = *(char**)(curr + 608);
                    (*(void (**)(void*, int, void*, void*))(vtbl + 108))(curr + *(short*)(vtbl + 104), 6, curr,
                                                                       lbl_802A7B68);
                }
            }
            Next(it);
        }
    test:
        if (HasPtr(curr)) goto body;
    }
}
