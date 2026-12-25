// Vexx (GJXP51) - Span Area 1: fn_80160b68
// Address: 0x80160B68 - 0x80161050 (size 0x4E8)
// Symbol: Apply__21CSpecialCaseLinkEventCFP6CActorP6CActorP6CActor (Apply__21CSpecialCaseLinkEventCFP6CActorP6CActorP6CActor)
// Suggested PS2 name: CSpecialCaseLinkEvent::Apply(CActor*, CActor*, CActor*) const

struct dynamic_cast_info_type {
    const dynamic_cast_info_type* m_parent;
};

extern "C" {
extern const dynamic_cast_info_type m_dynamic_cast_info__13CPlayerObject;
extern const dynamic_cast_info_type m_dynamic_cast_info__9CCreature;
}

extern "C" {
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const dynamic_cast_info_type* target, const dynamic_cast_info_type* base);
}

struct CActorVtbl {
    int m_pad0;
    int m_pad4;
    short m_adj;
    short m_pad10;
    const dynamic_cast_info_type* (*m_getInfo)(void*);
};

struct CActor {
    char m_pad0[80];
    float m_value;          // 80
    char m_pad84[4];
    char* m_level;          // 88
    char m_pad92[516];
    CActorVtbl* m_vtbl;     // 608

    const dynamic_cast_info_type* GetInfo() {
        return m_vtbl->m_getInfo((char*)this + m_vtbl->m_adj);
    }
};

static inline bool InRange(int v, int lo, int hi) {
    return v >= lo && v <= hi;
}

static inline bool InRange(float v, float lo, float hi) {
    return v >= lo && v <= hi;
}

template <const dynamic_cast_info_type* Type>
static inline bool IsKindOf(CActor* actor) {
    bool result = false;
    const dynamic_cast_info_type* info = actor->GetInfo();
    const dynamic_cast_info_type* type = Type;
    if (type == info ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             type, info->m_parent) != 0)) {
        result = true;
    }
    return result;
}

template <const dynamic_cast_info_type* Type>
static inline CActor* ActorCast(CActor* actor) {
    if (actor != 0 && IsKindOf<Type>(actor)) {
        return actor;
    }
    return 0;
}

struct CActorTree {
    CActor* m_root;
    int m_pad;
    int m_count;
};

extern "C" void __pp__Q210CActorTree18CConstDeepIteratorFv(void* it);

struct CConstDeepIterator {
    CActor* m_node;
    CConstDeepIterator(const CActorTree* tree) {
        m_node = tree->m_count != 0 ? tree->m_root : 0;
    }
    bool HasMore() const { return m_node != 0; }
    CActor* operator*() const { return m_node; }
    void operator++() { __pp__Q210CActorTree18CConstDeepIteratorFv(this); }
};

namespace x_std {
class string {
public:
    // The declared copy constructor makes the class BLKmode: its stack slot
    // is rounded to 8 bytes (retail frame: string at 8, iterators at 16/20).
    string(const char* s);
    string(const string& rhs);
    ~string() {
        if (m_data != m_EmptyData) {
            Delete();
        }
    }
    const char* c_str() const { return m_data; }
    void Delete();

    char* m_data;
    static char* m_EmptyData;
};
}

static inline void SetCalculatorMemory(char* level, int slot, float value) {
    float* p = *(float**)(level + 424) + slot;
    *p = value;
}

struct CSpecialCaseLinkEvent {
    char m_pad0[44];
    int m_type;      // 44
    float m_param0;  // 48
    float m_param1;  // 52
};

extern "C" {
extern void* _g_JinxedGame;
extern const char lbl_80276154[]; // "Vexx special case link"
extern const char lbl_8027616C[]; // "Special case event juggle count - calculator memory must be in 1..10"
extern const char lbl_802761B4[]; // "Special case event juggle count - target should be creature"
extern const char lbl_802761F0[]; // "Special case event creature stunned count - calculator memory must be in 1..10"
extern const char lbl_80276240[]; // "$\\data\\levels\\world4\\gate_beta\\gate_beta.atr"

void NarrateLink__5CGameFP6CActorPCce(void* game, CActor* actor, const char* fmt, ...);
void DeterminePauseMenuHintText(const CSpecialCaseLinkEvent* self, CActor* a1, CActor* a2);
void MovedByLinkEvent__13CPlayerObjectFv(CActor*);
void LogWarning__5CGameFPCce(void* game, const char* msg, ...);
void CorrectWorldAndHeartCounters(const CSpecialCaseLinkEvent* self, CActor* actor, bool flag);
void AdjustCreditTextTimer__21CSpecialCaseLinkEventCFR6CActorR6CActor(const CSpecialCaseLinkEvent* self, CActor* a1, CActor* a2);
void SetGlobalFingerToSelectedHeartActor(const CSpecialCaseLinkEvent* self, CActor* a1, int mode);
void SetHideTime__6CActorFf(CActor* actor, float val);
void fn_8024FD70(void*);
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(void*);
void fn_80161C30(const CSpecialCaseLinkEvent* self);
const char* DataFileName__5CGameCFPCc(void* game, const char* path);
char* FindLevelByFileName__5CGameCFPCc(void* game, const char* filename);
void RemoveLevel__5CGameFP6CLevel(void* game, char* level);
}

extern "C" void Apply__21CSpecialCaseLinkEventCFP6CActorP6CActorP6CActor(const CSpecialCaseLinkEvent* self, CActor* unused, CActor* source, CActor* target) {
    void* game = _g_JinxedGame;
    char* level = target->m_level;

    NarrateLink__5CGameFP6CActorPCce(game, target, lbl_80276154);

    switch (self->m_type) {
    case 0:
        DeterminePauseMenuHintText(self, source, target);
        break;

    case 1: {
        CActor* a = ActorCast<&m_dynamic_cast_info__13CPlayerObject>(source);
        if (a != 0) {
            MovedByLinkEvent__13CPlayerObjectFv(a);
        }
        break;
    }

    case 2: {
        int slot = (int)self->m_param0;
        CActor* creature = ActorCast<&m_dynamic_cast_info__9CCreature>(target);
        bool valid = InRange(slot, 1, 10);
        if (!valid) {
            LogWarning__5CGameFPCce(game, lbl_8027616C);
        } else if (creature == 0) {
            LogWarning__5CGameFPCce(game, lbl_802761B4);
        } else {
            SetCalculatorMemory(level, slot, (float)*(int*)((char*)creature + 1140));
        }
        break;
    }

    case 3:
    case 4:
        CorrectWorldAndHeartCounters(self, source, self->m_type == 3);
        break;

    case 5:
        AdjustCreditTextTimer__21CSpecialCaseLinkEventCFR6CActorR6CActor(self, source, target);
        break;

    case 6:
        break;

    case 7:
        SetGlobalFingerToSelectedHeartActor(self, source, 0);
        break;

    case 8:
        SetGlobalFingerToSelectedHeartActor(self, source, 1);
        break;

    case 9:
        SetGlobalFingerToSelectedHeartActor(self, source, 2);
        break;

    case 10: {
        for (CConstDeepIterator it(*(CActorTree**)(target->m_level + 172)); it.HasMore(); ++it) {
            CActor* node = *it;
            bool inRange = InRange(node->m_value, self->m_param0, self->m_param1);
            if (inRange) {
                SetHideTime__6CActorFf(node, -1.0f);
            }
        }
        break;
    }

    case 11: {
        for (CConstDeepIterator it(*(CActorTree**)(target->m_level + 172)); it.HasMore(); ++it) {
            CActor* node = *it;
            bool inRange = InRange(node->m_value, self->m_param0, self->m_param1);
            if (inRange) {
                SetHideTime__6CActorFf(node, 0.0f);
            }
        }
        break;
    }

    case 12: {
        int slot = (int)self->m_param0;
        void* list = level + 920;
        fn_8024FD70(list);
        int count = size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(list);
        bool valid = InRange(slot, 1, 10);
        if (!valid) {
            LogWarning__5CGameFPCce(game, lbl_802761F0);
        } else {
            SetCalculatorMemory(level, slot, (float)count);
        }
        break;
    }

    case 13:
        fn_80161C30(self);
        break;

    case 14: {
        x_std::string name(DataFileName__5CGameCFPCc(game, lbl_80276240));
        char* found = FindLevelByFileName__5CGameCFPCc(game, name.c_str());
        if (found != 0) {
            *(int*)(found + 72) &= ~0x300;
            RemoveLevel__5CGameFP6CLevel(game, found);
        }
        break;
    }
    }
}
