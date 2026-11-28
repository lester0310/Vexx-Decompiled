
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
extern void* lbl_802B6500;
extern void* lbl_802B6828;
extern void* lbl_802B6858;
extern void* lbl_802B6888;

void LogWarning__5CGameFPCce(void* game, const char* fmt, ...);
int safe_get_world_limits(void* level, void* minPos, void* maxPos);
void Setup__6CActorFv(void* actor);
void* __nw__FUi(unsigned int size);
void fn_8019B83C(char* self, int index, void* val);
int x_strcmp__FPCcT0(const char* s1, const char* s2);
void fn_802256C0(void* it);
void* FindHistoryItem__10CHistoriesCFPCcUs(void* histories, const char* name, unsigned short id);
int fn_80043CC8(void* game, void* item);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const void* sp);
void AddAssociatesIntermediate(void* actor);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
void SetPosition__6CActorFRC7vector3(void* actor, const void* pos);
void fn_801936B4(void* a, void* b);
void fn_8019BA54(void* actor, const void* pos);
void SpawnActor__6CLevelFP6CActorP6CActor(void* level, void* actor, void* parent);
void* Player__6CLevelCFi(void* level, int idx);
void fn_801933F0(void* player, int val);
void fn_801F06D0(void* actor, int val);
void BuildAngles__15CSchizoRotationFRC10quaternion(void* outAngles, const void* quat);
float fn_800D55A0(void* player, const void* pos);

struct Vec3 {
    float x, y, z;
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

void fn_8019CEC0(char* self) {
    char* level = *(char**)(self + 88);
    *(int*)(self + 708) = 0;
    if (*(void**)(level + 940) != 0) {
        LogWarning__5CGameFPCce(*(void**)_g_Game, lbl_8027D7E0, *(void**)(level + 80));
    }
    *(void**)(level + 940) = self;
    Vec3* maxPos = (Vec3*)(self + 732);
    Vec3* minPos = (Vec3*)(self + 720);
    safe_get_world_limits(level, maxPos, minPos);

    Vec3 sumPos;
    sumPos.x = *(float*)(self + 720) + *(float*)(self + 732);
    sumPos.y = minPos->y + maxPos->y;
    sumPos.z = minPos->z + maxPos->z;

    Vec3* center = (Vec3*)(self + 744);
    *center = sumPos;
    center->x *= lbl_8027D87C;
    center->y *= lbl_8027D87C;
    center->z *= lbl_8027D87C;

    Setup__6CActorFv(self);

    void* m0 = __nw__FUi(4);
    *(void**)m0 = &lbl_802B6888;
    fn_8019B83C(self, 0, m0);

    void* m1 = __nw__FUi(4);
    *(void**)m1 = &lbl_802B6858;
    fn_8019B83C(self, 1, m1);

    void* m2 = __nw__FUi(4);
    *(void**)m2 = &lbl_802B6828;
    fn_8019B83C(self, 2, m2);

    void* spawnPoints[3];
    CActorTree* tree = *(CActorTree**)(*(char**)(self + 88) + 172);
    for (CActorTree::CIterator it(tree); it.HasMore(); fn_802256C0(&it)) {
        char* node = (char*)*it;
        const char* name = *(const char**)(node + 116);
        if (x_strcmp__FPCcT0(name, lbl_802A7B40) == 0) {
            spawnPoints[0] = node;
        } else if (x_strcmp__FPCcT0(name, lbl_802A7B44) == 0) {
            spawnPoints[1] = node;
        } else if (x_strcmp__FPCcT0(name, lbl_802A7B48) == 0) {
            spawnPoints[2] = node;
        } else if (x_strcmp__FPCcT0(name, lbl_802A7B4C) == 0) {
            *(void**)(self + 852) = node;
        } else if (x_strcmp__FPCcT0(name, lbl_802A7B50) == 0) {
            *(void**)(self + 860) = node;
        }
    }

    if (*(void**)(self + 852) == 0) {
        LogWarning__5CGameFPCce(*(void**)_g_Game, lbl_8027D848);
    }

    char* jinxed = *(char**)_g_JinxedGame;
    void* hItem = FindHistoryItem__10CHistoriesCFPCcUs(*(void**)(jinxed + 176), lbl_80273C84, 21);
    int histVal = fn_80043CC8(jinxed, hItem);
    int shadowCount = 3 - histVal;

    if (shadowCount > 0) {
        float f31_val = lbl_8027D880;
        int idx = 0;
        for (int i = shadowCount; i > 0; --i) {
            char* vtbl = *(char**)(self + 608);
            typedef void (*VFn)(void*, int, void*, const char*);
            VFn fn = *(VFn*)(vtbl + 108);
            fn(self + *(short*)(vtbl + 104), 6, self, lbl_8027D86C);

            void* sp520 = *(void**)(self + 520);
            void* actor29 = (sp520 != 0) ? __opP6CActor__Ct8safe_ptr1Z6CActor((char*)sp520 + 36) : 0;
            char* target = (char*)spawnPoints[idx];

            AddAssociatesIntermediate(actor29);
            link__t8safe_ptr1Z6CActorP6CActor((char*)actor29 + 36, target);

            Vec3 pos = *(Vec3*)(target + 72);
            pos.y += f31_val;
            SetPosition__6CActorFRC7vector3(actor29, &pos);

            vtbl = *(char**)(self + 608);
            typedef void* (*VFn872)(void*);
            VFn872 fn872 = *(VFn872*)(vtbl + 876);
            void* r30 = fn872(self + *(short*)(vtbl + 872));

            idx++;
            SetPosition__6CActorFRC7vector3(r30, target + 72);
            *(void**)((char*)r30 + 616) = actor29;
            fn_801936B4(actor29, r30);
            fn_8019BA54(r30, self + 72);
            SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(self + 88), r30, 0);
        }
    }

    *(int*)(self + 684) = shadowCount;
    *(int*)(self + 676) = shadowCount + 1;

    for (int p = 0; p < *(int*)(self + 676); ++p) {
        char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), p);
        if (*(void**)(player + 648) != 0) {
            *(int*)(player + 544) |= 8;
        } else {
            *(void**)(self + 856) = player;
        }
        *(void**)(self + 788 + p * 4) = player;
        *(void**)(self + 804 + p * 4) = player;
        *(int*)(player + 1468) = p;
    }

    if (*(int*)(self + 684) + 1 > 0) {
        int r24 = 0;
        for (int p = 0; p < *(int*)(self + 684) + 1; ++p) {
            char* player = (char*)Player__6CLevelCFi(*(void**)(self + 88), p);
            if (*(void**)(player + 648) == 0) {
                fn_801933F0(player, r24);
                char* actor = (char*)__nw__FUi(752);
                fn_801F06D0(actor, 1);
                *(void**)(actor + 608) = &lbl_802B6500;
                *(void**)(actor + 616) = player;
                SpawnActor__6CLevelFP6CActorP6CActor(*(void**)(self + 88), actor, 0);

                char* vtbl = *(char**)(actor + 608);
                typedef void (*VFn792)(void*);
                VFn792 fn792 = *(VFn792*)(vtbl + 796);
                fn792(actor + *(short*)(vtbl + 792));

                fn_801936B4(player, actor);
                fn_8019BA54(actor, self + 72);

                *(unsigned char*)(player + 50) |= 2;
                if (*(void**)(player + 244) != 0) {
                    *(int*)(player + 244) = 0;
                    Vec3 angles;
                    BuildAngles__15CSchizoRotationFRC10quaternion(&angles, player + 248);
                    *(Vec3*)(player + 264) = angles;
                }
                float retAngle = fn_800D55A0(player, self + 72);
                r24++;
                *(float*)(player + 268) += retAngle;
            }
        }
    }
}
}
