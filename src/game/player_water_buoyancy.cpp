// Vexx (GJXP51) - 0x80178534 - 0x801787B0 (size 0x27C)
//
// Switches the player to a swimming (or drowning) state on entering water and
// throws off any enemies that are holding on. Returns 0 if already submerged.
// PS2 name: CPlayerObject::EnterWater() (medium confidence)
// Owns .rodata 0x8027A584-0x8027A590, so the float constants must stay literals.

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8

    bool IsValid() const { return m_actor != 0; }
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

struct CAction {
    char pad0[36];
    int m_loops; // 36
};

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
    char pad0[324];
    CAction* m_action;   // 324
    char pad148[512 - 328];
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

struct CFollowCamera;
struct CCollision;

struct CPlayerObject : CActor {
    char pad264[1328 - 612];
    char m_floor[2084 - 1328]; // 1328, a CCollision
    float m_fallTime;       // 2084
    char pad828[2220 - 2088];
    int m_surface;          // 2220
    char pad8B0[2756 - 2224];
    CActorList m_inhibitors; // 2756
    char padAD8[2808 - 2776];
    float m_waterBlend;     // 2808
    char padAFC[2832 - 2812];
    int m_enteringWater;    // 2832
    int m_inWater;          // 2836
    char padB18[3144 - 2840];
    int m_onLand;           // 3144
    char padC4C[3232 - 3148];
    float m_swimTime;       // 3232
    float m_treadTime;      // 3236
    char padCA8[3244 - 3240];
    int m_drowned;          // 3244
    char padCB0[3376 - 3248];
    int m_controlLocked;    // 3376

    bool HasAction() const { return m_action != 0; }
};

extern "C" {
CFollowCamera* GetJinxedCamera__13CPlayerObjectFv(CPlayerObject*);
void SetFollowLookatYBlendOverride__13CJinxedCameraFf(CFollowCamera*, float);
void LoseCurrentPowerup__13CPlayerObjectFv(CPlayerObject*);
void ZeroPitchAndRoll__13CPlayerObjectFv(CPlayerObject*);
int InGroundWalkingMode__13CPlayerObjectCFv(const CPlayerObject*);
int fn_80196C74(CPlayerObject*);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
void DropCarriedActor__13CPlayerObjectFv(CPlayerObject*);
}

extern "C" int EnterWater__13CPlayerObjectFv(CPlayerObject* self) {
    if (self->m_surface == 2) {
        return 0;
    }
    if (GetJinxedCamera__13CPlayerObjectFv(self)) {
        SetFollowLookatYBlendOverride__13CJinxedCameraFf(GetJinxedCamera__13CPlayerObjectFv(self), 1.0f);
    }
    if (self->m_surface == 1) {
        self->SetState(129);
        LoseCurrentPowerup__13CPlayerObjectFv(self);
    }
    int state = 63;
    ZeroPitchAndRoll__13CPlayerObjectFv(self);
    self->m_fallTime = 0.0f;
    self->m_waterBlend = -1.0f;
    self->m_treadTime = 0.0f;
    self->m_swimTime = 0.0f;
    if (self->IsDead()) {
        if (self->HasAction()) {
            self->m_action->m_loops = 0;
        }
        state = 119;
        self->m_drowned = 1;
    } else if (!InGroundWalkingMode__13CPlayerObjectCFv(self) || !fn_80196C74(self)) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->m_floor, 1)) {
            state = self->m_surface == 3 ? 216 : 66;
        } else {
            state = self->m_surface == 3 ? 219 : 65;
        }
    }
    self->SetState(state);
    self->m_inWater = 1;
    self->m_enteringWater = 1;
    for (CActorIterator it = self->m_inhibitors.begin(), end = self->m_inhibitors.end(); it != end; ++it) {
        if ((*it).IsValid()) {
            __rf__17safe_ptrCFv(&*it)->Release(self, 6, 0, 0);
        }
        erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&self->m_inhibitors, it);
    }
    if (self->m_controlLocked) {
        DropCarriedActor__13CPlayerObjectFv(self);
    }
    self->m_onLand = 0;
    return 1;
}
