// Vexx (GJXP51) - 0x8017ED88 - 0x8017F180 (size 0x3F8)
//
// Runs while enemies are holding the player. Drops dead holders from the list,
// raises or decays the break-free meter from the stick, and releases everyone
// once it passes the limit.
// PS2 name: CPlayerObject::ManageInhibitedState(float)
// Built with -mps-float. Owns .rodata 0x8027A788-0x8027A7A0, so the float
// constants must stay literals.

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
};

struct CActorNode {
    CActorNode* m_next; // 0
    CActorNode* m_prev;
    safe_ptr m_value;   // 8
};

struct CActorIterator {
    CActorNode* m_node;

    
    safe_ptr& operator*() const { return m_node->m_value; }
    CActorIterator& operator++() {
        m_node = m_node->m_next;
        return *this;
    }
    bool operator!=(const CActorIterator& o) const { return m_node != o.m_node; }
};

struct CActorList;

extern "C" {
bool empty__Q25x_std_list(const CActorList*);
CActorIterator begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(CActorList*, ...);
CActorIterator SetThickness__4CFogPc(CActorList*, ...); // list::end()
CActorIterator erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(CActorList*, CActorIterator, ...);
CActor* __rf__17safe_ptrCFv(const safe_ptr*);
}

struct CActorList {
    int m_data[5];

    bool empty() const { return empty__Q25x_std_list(this); }
    CActorIterator begin() { return begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    CActorIterator end() { return SetThickness__4CFogPc(this); }
    void erase(CActorIterator it) { erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(this, it); }
};

static inline float Max(float a, float b) { return a >= b ? a : b; }

struct CHealth {
    int m_0;
    float m_amount; // 4
};

// Reserves ten vtable slots.
#define SLOTS10(n) \
    virtual void slot##n##0(); \
    virtual void slot##n##1(); \
    virtual void slot##n##2(); \
    virtual void slot##n##3(); \
    virtual void slot##n##4(); \
    virtual void slot##n##5(); \
    virtual void slot##n##6(); \
    virtual void slot##n##7(); \
    virtual void slot##n##8(); \
    virtual void slot##n##9();

struct CActor {
    char pad0[512];
    CHealth* m_health;   // 512
    char pad204[608 - 516];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    SLOTS10(41_)
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void Release(CActor* from, int reason, int a, int b); // +432
    SLOTS10(55_)
    SLOTS10(65_)
    virtual void slot75();
    virtual void SetState(int state); // +608

    bool IsDead() const { return m_health == 0 || m_health->m_amount <= 0.0f; }
};

struct CHistories;
struct CHistoryItem;

struct CGame {
    char pad0[176];
    CHistories* m_histories; // 176
};

struct CPlayerObject : CActor {
    char pad264[1296 - 612];
    float m_breakLimit;     // 1296
    float m_decayInterval;  // 1300
    float m_breakPerMash;   // 1304
    float m_breakDecay;     // 1308
    float m_struggleLimit;  // 1312
    char pad524[2124 - 1316];
    int m_carried;          // 2124
    char pad850[2756 - 2128];
    CActorList m_inhibitors; // 2756
    int m_wasInhibited;     // 2776
    float m_decayTimer;     // 2780
    float m_break;          // 2784
    char padAE4[2804 - 2788];
    void* m_meter;          // 2804
    char padAF8[3376 - 2808];
    int m_controlLocked;    // 3376

    void DecayBreak() {
        m_break -= m_breakDecay;
        m_break = Max(m_break, 0.0f);
    }
    void ResetDecay() { m_decayTimer = 0.0f; }
};

extern "C" {
extern CGame* _g_JinxedGame;
extern char lbl_80309C0C[];
extern const char lbl_8027A75C[]; // "Inhib. Break : %6.3f"
extern const char lbl_8027A774[]; // "Inhib. Scale : %d"
extern const char lbl_80273BF4[]; // history path

int TestForJoystickDirectionSnap__13CPlayerObjectCFv(CPlayerObject*);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, void* meter, int value, int, int, int, int);
void Fall__13CPlayerObjectFi(CPlayerObject*, int);
CHistoryItem* FindHistoryItem__10CHistoriesCFPCcUs(CHistories*, const char*, unsigned short);
int HistoryItemValue__5CGameFUi(CGame*, CHistoryItem*);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
}

static inline void SetMeter(CPlayerObject* self, int value) { SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, self->m_meter, value, 0, 0, 1, 0); }

extern "C" void ManageInhibitedState__13CPlayerObjectFf(CPlayerObject* self, float elapsed) {
    bool inhibited = !self->m_inhibitors.empty();
    if (inhibited) {
        for (CActorIterator it = self->m_inhibitors.begin(), end = self->m_inhibitors.end(); it != end; ++it) {
            if ((*it).m_actor == 0) {
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&self->m_inhibitors, it);
            }
        }
        if (!self->m_controlLocked && TestForJoystickDirectionSnap__13CPlayerObjectCFv(self)) {
            self->m_break += self->m_breakPerMash;
            self->ResetDecay();
        } else {
            self->m_decayTimer += elapsed;
            if (self->m_decayTimer > self->m_decayInterval) {
                self->DecayBreak();
                self->ResetDecay();
            }
        }
        SetMeter(self, (int)((1.0f - self->m_break / self->m_breakLimit) * 100.0f));
        if (self->m_break > self->m_struggleLimit) {
            self->SetState(161);
        }
        if (self->m_break > self->m_breakLimit || self->m_inhibitors.empty() || self->IsDead()) {
            SetMeter(self, -10);
            for (CActorIterator it = self->m_inhibitors.begin(), end = self->m_inhibitors.end(); it != end; ++it) {
                __rf__17safe_ptrCFv(&*it)->Release(self, 6, 0, 0);
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&self->m_inhibitors, it);
            }
            if (!self->IsDead()) {
                if (self->m_carried) {
                    self->SetState(162);
                } else {
                    Fall__13CPlayerObjectFi(self, 1);
                }
            }
        }
        self->m_wasInhibited = 1;
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A75C, 10.0f, 320.0f, self->m_break);
        CGame* game = _g_JinxedGame;
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A774, 10.0f, 350.0f,
                                       HistoryItemValue__5CGameFUi(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273BF4, 66)));
    } else {
        if (self->m_wasInhibited) {
            SetMeter(self, -10);
            self->m_wasInhibited = inhibited;
        }
    }
}
