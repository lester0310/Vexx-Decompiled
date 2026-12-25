extern "C" {
extern void* _g_Game;
extern void* _g_JinxedGame;

extern const char lbl_8027D7E0[]; // "Level %s has multiple mini-game referees."
extern const char lbl_8027D848[]; // "Arena did not have bounding region."
extern const char lbl_8027D86C[]; // "SpawnShadowVexx"
extern const char lbl_80273C84[]; // "$\\Data\\History\\Multiplayer.hst"

extern const char* lbl_802A7B40; // "VexxPoint1"
extern const char* lbl_802A7B44; // "VexxPoint2"
extern const char* lbl_802A7B48; // "VexxPoint3"
extern const char* lbl_802A7B4C; // "ArenaRegion"
extern const char* lbl_802A7B50; // "VEXXCURSOR"

extern const float lbl_8027D87C; // 0.5f
extern const float lbl_8027D880; // 0.6f
extern void* __vt__Q28MiniGame12CRingsGameAI;
extern void* lbl_802B6828;
extern void* lbl_802B6858;
extern void* lbl_802B6888;

void LogWarning__5CGameFPCce(void* game, const char* fmt, ...);
int safe_get_world_limits(void* level, void* minPos, void* maxPos);
void Setup__6CActorFv(void* actor);
void* __nw__FUi(unsigned int size);
void AddState__13CStateMachineFUiPQ213CStateMachine6CState(char* self, int index, void* val);
int x_strcmp__FPCcT0(const char* s1, const char* s2);
void fn_802256C0(void* it);
void* FindHistoryItem__10CHistoriesCFPCcUs(void* histories, const char* name, unsigned short id);
int HistoryItemValue__5CGameFUi(void* game, void* item);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* sp);
void* AddAssociatesIntermediate(void* actor);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
void SetPosition__6CActorFRC7vector3(void* actor, const void* pos);
void fn_801936B4(void* a, void* b);
void MoveTo__11CBaseVexxAIFRC7vector3(void* actor, const void* pos);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void* Player__6CLevelCFi(void* level, int idx);
void fn_801933F0(void* player, int val);
void __ct__Q28MiniGame17CJinxedMiniGameAIFUi(void* actor, int val);
void BuildAngles__15CSchizoRotationFRC10quaternion(void* outAngles, const void* quat);
float fn_800D55A0(void* player, const void* pos);
}

struct Vec3 {
    float x, y, z;
};

struct SpawnStorage {
    char bytes[752];
};

struct CPlayer {
    bool HasController() const {
        return *(void**)((const char*)this + 648) != 0;
    }
};

struct CActorTree {
    void* m_root;
    int pad;
    int m_count;

    class CIterator {
    public:
        void* m_node;
        CIterator(const CActorTree* tree)
            : m_node(tree->m_count != 0 ? tree->m_root : 0) {}
        bool HasMore() const { return m_node != 0; }
        void* operator*() const { return m_node; }
    };
};

extern "C" void Setup__Q28MiniGame16CMiniGameRefereeFv(char* self) {
    char* level = *(char**)(self + 88);
    *(int*)(self + 708) = 0;
    if (*(void**)(level + 940) != 0) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8027D7E0, *(void**)(level + 80));
    }
    *(void**)(level + 940) = self;
    Vec3* maxPos = (Vec3*)(self + 732);
    Vec3* minPos = (Vec3*)(self + 720);
    safe_get_world_limits(level, maxPos, minPos);

    {
        Vec3 sumPos;
        sumPos.x = maxPos->x + minPos->x;
        sumPos.y = maxPos->y + minPos->y;
        sumPos.z = maxPos->z + minPos->z;

        Vec3* center = (Vec3*)(self + 744);
        *center = sumPos;
        center->x *= lbl_8027D87C;
        center->y *= lbl_8027D87C;
        center->z *= lbl_8027D87C;
    }

    Setup__6CActorFv(self);

    void* m0 = __nw__FUi(4);
    *(void**)m0 = &lbl_802B6888;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 0, m0);

    void* m1 = __nw__FUi(4);
    *(void**)m1 = &lbl_802B6858;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 1, m1);

    void* m2 = __nw__FUi(4);
    *(void**)m2 = &lbl_802B6828;
    AddState__13CStateMachineFUiPQ213CStateMachine6CState(self, 2, m2);

    void* spawnPoints[3];
    CActorTree* tree = *(CActorTree**)(*(char**)(self + 88) + 172);
    for (CActorTree::CIterator it(tree); it.HasMore(); fn_802256C0(&it)) {
        if (x_strcmp__FPCcT0(*(const char**)((char*)*it + 116), lbl_802A7B40) == 0) {
            spawnPoints[0] = *it;
        } else if (x_strcmp__FPCcT0(*(const char**)((char*)*it + 116), lbl_802A7B44) == 0) {
            spawnPoints[1] = *it;
        } else if (x_strcmp__FPCcT0(*(const char**)((char*)*it + 116), lbl_802A7B48) == 0) {
            spawnPoints[2] = *it;
        } else if (x_strcmp__FPCcT0(*(const char**)((char*)*it + 116), lbl_802A7B4C) == 0) {
            *(void**)(self + 852) = *it;
        } else if (x_strcmp__FPCcT0(*(const char**)((char*)*it + 116), lbl_802A7B50) == 0) {
            *(void**)(self + 860) = *it;
        }
    }

    if (*(void**)(self + 852) == 0) {
        LogWarning__5CGameFPCce(_g_Game, lbl_8027D848);
    }

    char* jinxed = (char*)_g_JinxedGame;
    void* hItem = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), lbl_80273C84, 21);
    int histVal = HistoryItemValue__5CGameFUi(jinxed, hItem);
    int shadowCount = 3 - histVal;

    int p;
    if (shadowCount > 0) {
        // Keep the initial count separate from the loop test. This keeps
        // the SpawnShadowVexx address in the call sequence on ProDG.
        int remaining;
        do {
            remaining = shadowCount;
        } while (0);

        Vec3 position;
        Vec3* spawnPos = &position;
        float heightOffset = lbl_8027D880;
        int idx = 0;
        p = remaining;
        while (p != 0) {
            char* vtbl = *(char**)(self + 608);
            typedef void (*VFn)(void*, int, void*, const char*);
            VFn fn = *(VFn*)(vtbl + 108);
            fn(self + *(short*)(vtbl + 104), 6, self, lbl_8027D86C);

            void* actorSource = *(void**)(self + 520);
            void* associate = (actorSource != 0) ? __opP6CActor__Ct8safe_ptr1Z6CActor((char*)actorSource + 36) : 0;
            char* target = *(char**)((unsigned int)idx + (unsigned int)spawnPoints);

            link__t8safe_ptr1Z6CActorP6CActor((char*)AddAssociatesIntermediate(associate) + 36, target);

            char* spawnPoint = *(char**)((unsigned int)idx + (unsigned int)spawnPoints);
            const int* xyz = (const int*)(spawnPoint + 72);
            int xBits = xyz[0];
            int yBits = xyz[1];
            int zBits = xyz[2];
            ((int*)&position)[0] = xBits;
            ((int*)spawnPos)[1] = yBits;
            ((int*)spawnPos)[2] = zBits;
            position.y += heightOffset;
            SetPosition__6CActorFRC7vector3(associate, spawnPos);

            vtbl = *(char**)(self + 608);
            typedef void* (*VFn872)(void*);
            VFn872 fn872 = *(VFn872*)(vtbl + 876);
            void* shadow = fn872(self + *(short*)(vtbl + 872));

            char* target2 = *(char**)((unsigned int)idx + (unsigned int)spawnPoints);
            idx += 4;
            SetPosition__6CActorFRC7vector3(shadow, target2 + 72);
            // Keep the owner field address separate from its store.
            void** ownerSlot;
            do {
                ownerSlot = (void**)((char*)shadow + 616);
            } while (0);
            *ownerSlot = associate;
            fn_801936B4(associate, shadow);
            MoveTo__11CBaseVexxAIFRC7vector3(shadow, self + 72);
            SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(self + 88), shadow, 0);
            --p;
        }
    }

    *(int*)(self + 684) = shadowCount;
    *(int*)(self + 676) = shadowCount + 1;

    for (p = 0; p < *(int*)(self + 676); ++p) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), p);
        if (!((CPlayer*)player)->HasController()) {
            *(void**)(self + 856) = player;
        } else {
            *(int*)(player + 544) |= 8;
        }
        void** listB = (void**)(self + 804);
        listB[p - 4] = player;
        listB[p] = player;
        *(int*)(player + 1468) = p;
    }

    int shadowIndex = 0;
    for (p = 0; p < *(int*)(self + 684) + 1; ++p) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), p);
        if (!((CPlayer*)player)->HasController()) {
            fn_801933F0(player, shadowIndex);
            char* actor = (char*)new SpawnStorage;
            __ct__Q28MiniGame17CJinxedMiniGameAIFUi(actor, 1);
            void* lvl = *(void* volatile*)(self + 88);
            *(void**)(actor + 608) = &__vt__Q28MiniGame12CRingsGameAI;
            unsigned char saved[12];
            unsigned int actorData = *(volatile unsigned char*)(actor + 745);
            saved[0] = actorData;
            *(void**)(actor + 616) = player;
            SpawnActor__6CLevelFP6CActorP6CActor(lvl, actor, 0);

            actorData = *(unsigned int*)(actor + 608);
            char* vtbl = (char*)actorData;
            typedef void (*VFn792)(void*);
            VFn792 fn792 = *(VFn792*)(vtbl + 796);
            fn792(actor + *(short*)(vtbl + 792));

            fn_801936B4(player, actor);
            MoveTo__11CBaseVexxAIFRC7vector3(actor, self + 72);

            *(unsigned char*)(player + 50) |= 2;
            Vec3* rot = (Vec3*)(player + 264);
            if (*(void**)(player + 244) != 0) {
                *(int*)(player + 244) = 0;
                Vec3 angles;
                BuildAngles__15CSchizoRotationFRC10quaternion(&angles, player + 248);
                int a0 = ((int*)&angles)[0];
                int a1 = ((int*)&angles)[1];
                int a2 = ((int*)&angles)[2];
                ((int*)rot)[0] = a0;
                ((int*)rot)[1] = a1;
                ((int*)rot)[2] = a2;
            }
            float retAngle = fn_800D55A0(player, self + 72);
            shadowIndex++;
            rot->y += retAngle;
        }
    }
}
