// Vexx (GJXP51) - 0x8017ED88 - 0x8017F180 (size 0x3F8)
//
// Runs while enemies are holding the player. Drops dead holders from the list,
// raises or decays the break-free meter from the stick, and releases everyone
// once it passes the limit.
// PS2 name: CPlayerObject::ManageInhibitedState(float)
// Built with -mps-float. Owns .rodata 0x8027A788-0x8027A7A0, so the float
// constants must stay literals.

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

struct CHistories;
struct CHistoryItem;

struct CGame {
    char pad0[176];
    CHistories* m_histories; // 176
};

extern "C" {
extern CGame* _g_JinxedGame;
extern char lbl_80309C0C[];
extern const char lbl_8027A75C[]; // "Inhib. Break : %6.3f"
extern const char lbl_8027A774[]; // "Inhib. Scale : %d"
extern const char lbl_80273BF4[]; // history path

void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, void* meter, int value, int, int, int, int);
CHistoryItem* FindHistoryItem__10CHistoriesCFPCcUs(CHistories*, const char*, unsigned short);
int HistoryItemValue__5CGameFUi(CGame*, CHistoryItem*);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
}

static inline CActorList& Inhibitors(CPlayerObject* player) { return *reinterpret_cast<CActorList*>(player->m_inhibitors); }

static inline void SetMeter(CPlayerObject* self, int value) { SetHistoryItem__5CGameFUiiiiiP6CLevel(_g_JinxedGame, reinterpret_cast<void*>(self->unknown2804), value, 0, 0, 1, 0); }

static inline float Max(float a, float b) { return a >= b ? a : b; }

static inline void DecayBreak(CPlayerObject* player) {
    player->m_inhibitorBreakValue -= player->m_parameters.fBreakDecrease;
    player->m_inhibitorBreakValue = Max(player->m_inhibitorBreakValue, 0.0f);
}

static inline void ResetDecay(CPlayerObject* player) { player->m_inhibitorDecayTime = 0.0f; }

static inline bool IsDead(const CActor* actor) { return actor->m_health.Get() == 0 || actor->m_health->m_health <= 0.0f; }

void CPlayerObject::ManageInhibitedState(float elapsed) {
    bool inhibited = !Inhibitors(this).empty();
    if (inhibited) {
        for (CActorIterator it = Inhibitors(this).begin(), end = Inhibitors(this).end(); it != end; ++it) {
            if ((*it).m_target == 0) {
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&Inhibitors(this), it);
            }
        }
        if (!m_carried && TestForJoystickDirectionSnap()) {
            m_inhibitorBreakValue += m_parameters.fBreakIncrease;
            ResetDecay(this);
        } else {
            m_inhibitorDecayTime += elapsed;
            if (m_inhibitorDecayTime > m_parameters.fBreakDecreaseTimeout) {
                DecayBreak(this);
                ResetDecay(this);
            }
        }
        SetMeter(this, (int)((1.0f - m_inhibitorBreakValue / m_parameters.fBreakValue) * 100.0f));
        if (m_inhibitorBreakValue > m_parameters.fBreakValueToBeginShakeMode) {
            SetMode(161);
        }
        if (m_inhibitorBreakValue > m_parameters.fBreakValue || Inhibitors(this).empty() || IsDead(this)) {
            SetMeter(this, -10);
            for (CActorIterator it = Inhibitors(this).begin(), end = Inhibitors(this).end(); it != end; ++it) {
                __rf__17safe_ptrCFv(&*it)->HandleMessage(this, 6, 0, 0);
                erase__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorGQ35x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor8iterator(&Inhibitors(this), it);
            }
            if (!IsDead(this)) {
                if (unknown2124) {
                    SetMode(162);
                } else {
                    Fall(1);
                }
            }
        }
        m_wasInhibited = 1;
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A75C, 10.0f, 320.0f, m_inhibitorBreakValue);
        CGame* game = _g_JinxedGame;
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A774, 10.0f, 350.0f,
                                       HistoryItemValue__5CGameFUi(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, lbl_80273BF4, 66)));
    } else {
        if (m_wasInhibited) {
            SetMeter(this, -10);
            m_wasInhibited = inhibited;
        }
    }
}
