
struct Pair8 {
    int key;
    int val;
};

struct PairVec {
    void* alloc;
    Pair8* begin;
    Pair8* end;
    inline int Size() const { return end - begin; }
    inline const Pair8& operator[](int i) const { return begin[i]; }
};

struct CJinxedGame {
    static int HeartsInWorld(int world);
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_802763F4[];
extern const char lbl_80276464[];

void* InventoryHistory__11CJinxedGameCFv(void* game);
void LogWarning__5CGameFPCce(void* game, const char* msg, ...);
void SetCounter__6CActorFii(void* actor, int a, int b);

void CorrectWorldAndHeartCounters(void* unused, char* actor, int dirFlag) {
    (void)unused;
    void* game = _g_JinxedGame;
    char* tmp;
    char* p20C = *(char**)(actor + 0x20C);
    char* listObj;
    if (p20C != 0) {
        tmp = *(char**)(p20C + 0x44);
        listObj = tmp;
    } else {
        listObj = 0;
    }
    char* worldData = (char*)InventoryHistory__11CJinxedGameCFv(game);

    PairVec* vec;
    if (listObj == 0 || (vec = (PairVec*)(listObj + 4))->Size() <= 2) {
        LogWarning__5CGameFPCce(game, lbl_802763F4);
        return;
    }

    if (worldData == 0)
        return;

    Pair8* begin = vec->begin;
    int* pWorld = &begin[0].val;
    int* pHeart = &begin[2].val;

    while (*pWorld < 0)
        *pWorld += 9;
    while (*pWorld > 8)
        *pWorld -= 9;

    int maxHearts = CJinxedGame::HeartsInWorld(*pWorld + 1);
    while (*pHeart < 0)
        *pHeart += maxHearts;
    while (*pHeart >= maxHearts)
        *pHeart -= maxHearts;

    int w = *pWorld + 1;
    int step = (dirFlag != 0) ? 1 : -1;
    PairVec* worldsVec = (PairVec*)worldData;
    int startW = w;
    int found;
    do {
        w += step;
        if (w <= 0) {
            w = 9;
        } else if (w > 9) {
            w = 1;
        }
        found = 1;
        if ((*worldsVec)[w - 1].key == 0)
            found = 0;
        if (found == 0 && w == startW) {
            found = 1;
            w = 1;
        }
    } while (found == 0);

    SetCounter__6CActorFii(actor, 3, 0);
    SetCounter__6CActorFii(actor, 1, w - 1);

    typedef void (*VFn4)(void*, int, void*, const char*);
    tmp = *(char**)(actor + 0x260);
    char* vt = tmp;
    ((VFn4)*(void**)(vt + 0x6C))(actor + *(short*)(vt + 0x68), 6, 0, lbl_80276464);
}
}
