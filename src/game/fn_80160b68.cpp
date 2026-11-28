// Vexx (GJXP51) - Span Area 1: fn_80160b68
// Address: 0x80160B68 - 0x80161050 (size 0x4E8)
// Symbol: fn_80160B68 (fn_80160B68)

struct CActor {
    char pad[80];
    float m_posOrTimer; // 80
};

struct CActorTree {
    void* m_root;
    int m_pad;
    int m_count;

    class CConstDeepIterator {
    public:
        void* m_node;
        CConstDeepIterator(const CActorTree* tree)
            : m_node(tree->m_count != 0 ? tree->m_root : 0) {}

        bool HasMore() const { return m_node != 0; }
        void* operator*() const { return m_node; }
    };
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80276154[]; // "Vexx special case link"
extern const char lbl_8027616C[]; // "Special case event juggle count - calculator memory must be in 1..10"
extern const char lbl_802761B4[]; // "Special case event juggle count - target should be creature"
extern const char lbl_802761F0[]; // "Special case event creature stunned count - calculator memory must be in 1..10"
extern const char lbl_80276240[]; // "$\\data\\levels\\world4\\gate_beta\\gate_beta.atr"
extern const double lbl_80276270; // 4.5036e+15 (magic double for int-to-float)
extern const float lbl_80276278; // -1.0f
extern const float lbl_8027627C; // 0.0f
extern void* lbl_802A7A0C;
extern void* lbl_802A7D00;
extern char* m_EmptyData__Q25x_std6string;

void NarrateLink__5CGameFP6CActorPCce(void* game, void* actor, const char* fmt, ...);
void DeterminePauseMenuHintText__21CSpecialCaseLinkEventFP6CActorP6CActor(void* self, void* a1, void* a2);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(void* target, void* base);
void fn_801986D8(void*);
void LogWarning__5CGameFPCce(void* game, const char* msg, ...);
void CorrectWorldAndHeartCounters(void* self, void* actor, int flag);
void fn_80161D70(void* self, void* a1, void* a2);
void SetGlobalFingerToSelectedHeartActor(void* self, void* a1, int mode);
void fn_800BC8E4(void* actor, float val);
void __pp__Q210CActorTree18CConstDeepIteratorFv(void* it);
void fn_8024FD70(void*);
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void fn_80161C30(void* self);
const char* DataFileName__5CGameCFPCc(void* game, const char* path);
void __ct__Q25x_std6stringFPCc(void* str, const char* s);
void* FindLevelByFileName__5CGameCFPCc(void* game, const char* filename);
void fn_80043490(void* game, void* level);
void Delete__Q25x_std6stringFv(void* str);
}

static inline void* CastToCreature(void* actor) {
    if (actor == 0) return 0;
    char* vtbl = *(char**)((char*)actor + 608);
    short adj = *(short*)(vtbl + 8);
    void* (*getInfo)(void*) = *(void* (**)(void*))(vtbl + 12);
    void* info = getInfo((char*)actor + adj);
    if (info == &lbl_802A7D00) return actor;
    if (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7D00, *(void**)info) != 0) {
        return actor;
    }
    return 0;
}

static inline void* CastToTypeA0C(void* actor) {
    if (actor == 0) return 0;
    char* vtbl = *(char**)((char*)actor + 608);
    short adj = *(short*)(vtbl + 8);
    void* (*getInfo)(void*) = *(void* (**)(void*))(vtbl + 12);
    void* info = getInfo((char*)actor + adj);
    if (info == &lbl_802A7A0C) return actor;
    if (info != 0 && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(&lbl_802A7A0C, *(void**)info) != 0) {
        return actor;
    }
    return 0;
}

extern "C" void fn_80160B68(char* self, int unused_r4, char* r5, char* r6) {
    void* game = _g_JinxedGame;
    char* level = *(char**)(r6 + 88);

    NarrateLink__5CGameFP6CActorPCce(game, r6, lbl_80276154);

    int eventType = *(int*)(self + 44);
    switch (eventType) {
    case 0:
        DeterminePauseMenuHintText__21CSpecialCaseLinkEventFP6CActorP6CActor(self, r5, r6);
        break;

    case 1: {
        void* a = CastToTypeA0C(r5);
        if (a != 0) {
            fn_801986D8(a);
        }
        break;
    }

    case 2: {
        int r31 = (int)*(float*)(self + 48);
        void* targetCreature = CastToCreature(r6);
        if (r31 < 1 || r31 > 10) {
            LogWarning__5CGameFPCce(game, lbl_8027616C);
        } else if (targetCreature == 0) {
            LogWarning__5CGameFPCce(game, lbl_802761B4);
        } else {
            float count = (float)*(int*)((char*)targetCreature + 1140);
            float* calcMem = *(float**)(level + 424);
            calcMem[r31] = count;
        }
        break;
    }

    case 3:
    case 4: {
        int dirFlag = (eventType >= 4) ? 0 : 1;
        CorrectWorldAndHeartCounters(self, r5, dirFlag);
        break;
    }

    case 5:
        fn_80161D70(self, r5, r6);
        break;

    case 7:
        SetGlobalFingerToSelectedHeartActor(self, r5, 0);
        break;

    case 8:
        SetGlobalFingerToSelectedHeartActor(self, r5, 1);
        break;

    case 9:
        SetGlobalFingerToSelectedHeartActor(self, r5, 2);
        break;

    case 10: {
        char* curLevel = *(char**)(r6 + 88);
        CActorTree* tree = *(CActorTree**)(curLevel + 172);
        float minVal = *(float*)(self + 48);
        float maxVal = *(float*)(self + 52);
        for (CActorTree::CConstDeepIterator it(tree); it.HasMore(); __pp__Q210CActorTree18CConstDeepIteratorFv(&it)) {
            char* node = (char*)*it;
            float val = *(float*)(node + 80);
            if (val >= minVal && val <= maxVal) {
                fn_800BC8E4(node, lbl_80276278);
            }
        }
        break;
    }

    case 11: {
        char* curLevel = *(char**)(r6 + 88);
        CActorTree* tree = *(CActorTree**)(curLevel + 172);
        float minVal = *(float*)(self + 48);
        float maxVal = *(float*)(self + 52);
        for (CActorTree::CConstDeepIterator it(tree); it.HasMore(); __pp__Q210CActorTree18CConstDeepIteratorFv(&it)) {
            char* node = (char*)*it;
            float val = *(float*)(node + 80);
            if (val >= minVal && val <= maxVal) {
                fn_800BC8E4(node, lbl_8027627C);
            }
        }
        break;
    }

    case 12: {
        int r31 = (int)*(float*)(self + 48);
        void* listPtr = (void*)(level + 920);
        fn_8024FD70(listPtr);
        int sz = size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(listPtr);
        if (r31 < 1 || r31 > 10) {
            LogWarning__5CGameFPCce(game, lbl_802761F0);
        } else {
            float count = (float)sz;
            float* calcMem = *(float**)(level + 424);
            calcMem[r31] = count;
        }
        break;
    }

    case 13:
        fn_80161C30(self);
        break;

    case 14: {
        char strBuf[4];
        __ct__Q25x_std6stringFPCc(strBuf, DataFileName__5CGameCFPCc(game, lbl_80276240));
        char* targetLevel = (char*)FindLevelByFileName__5CGameCFPCc(game, *(char**)strBuf);
        if (targetLevel != 0) {
            *(int*)(targetLevel + 72) &= ~0x0000FF00;
            fn_80043490(game, targetLevel);
        }
        if (*(char**)strBuf != m_EmptyData__Q25x_std6string) {
            Delete__Q25x_std6stringFv(strBuf);
        }
        break;
    }

    default:
        break;
    }
}
