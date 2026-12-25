// Vexx (GJXP51) - 0x80178534 - 0x801787B0 (size 0x27C)
//
// Switches the player to a swimming (or drowning) state on entering water and
// throws off any enemies that are holding on. Returns 0 if already submerged.
// PS2 name: CPlayerObject::EnterWater() (medium confidence)
// Owns .rodata 0x8027A584-0x8027A590, so the float constants must stay literals.

#include "game/player.hpp"

struct CActorNode {
    CActorNode* m_next; // 0
    CActorNode* m_prev;
    ActorRef m_value;   // 8
};

struct CActorIterator {
    CActorNode* m_node;

    
    ActorRef& operator*() const { return m_node->m_value; }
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
CActor* __rf__17safe_ptrCFv(const ActorRef*);
}

struct CActorList {
    int m_data[5];

    bool empty() const { return empty__Q25x_std_list(this); }
    CActorIterator begin() { return begin__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(this); }
    CActorIterator end() { return SetThickness__4CFogPc(this); }
    void erase(CActorIterator it) { erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(this, it); }
};

struct CFollowCamera;

extern "C" {
void SetFollowLookatYBlendOverride__13CJinxedCameraFf(CFollowCamera*, float);
int fn_80196C74(CPlayerObject*);
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);
}

static inline bool IsValid(const ActorRef& ref) { return ref.m_target != 0; }

static inline CActorList& Inhibitors(CPlayerObject* player) { return *reinterpret_cast<CActorList*>(player->m_inhibitors); }

static inline bool HasAction(const CPlayerObject* player) { return player->m_mode.Get() != 0; }

static inline bool IsValid(const ActorRef* part) { return part->m_target != 0; }

static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }

int CPlayerObject::EnterWater() {
    if (m_powerup == 2) {
        return 0;
    }
    if (GetJinxedCamera()) {
        SetFollowLookatYBlendOverride__13CJinxedCameraFf(reinterpret_cast<CFollowCamera*>(GetJinxedCamera()), 1.0f);
    }
    if (m_powerup == 1) {
        SetMode(129);
        LoseCurrentPowerup();
    }
    int state = 63;
    ZeroPitchAndRoll();
    unknown2084 = 0.0f;
    unknown2808 = -1.0f;
    unknown3236 = 0.0f;
    unknown3232 = 0.0f;
    if (IsDead(this)) {
        if (HasAction(this)) {
            m_mode->m_isLocked = 0;
        }
        state = 119;
        unknown3244 = 1;
    } else if (!InGroundWalkingMode() || !fn_80196C74(this)) {
        if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(unknown1328, 1)) {
            state = m_powerup == 3 ? 216 : 66;
        } else {
            state = m_powerup == 3 ? 219 : 65;
        }
    }
    SetMode(state);
    unknown2836 = 1;
    unknown2832 = 1;
    for (CActorIterator it = Inhibitors(this).begin(), end = Inhibitors(this).end(); it != end; ++it) {
        if (IsValid(*it)) {
            __rf__17safe_ptrCFv(&*it)->HandleMessage(this, 6, 0, 0);
        }
        erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&Inhibitors(this), it);
    }
    if (m_carried) {
        DropCarriedActor();
    }
    unknown3144 = 0;
    return 1;
}
