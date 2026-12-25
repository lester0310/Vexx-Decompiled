
// Vexx (GJXP51) - Span Area 1: fn_8017dfc0
// Address: 0x8017DFC0 - 0x8017E100 (size 0x140)
// Symbol: PickUpNearbyCarryableActor__13CPlayerObjectFv (PickUpNearbyCarryableActor__13CPlayerObjectFv)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A724;

void fn_802256C0(void*);

class CActorTree {
public:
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

// Inline bool member keeps retail's materialised flag (li 1 / bne / li 0 / cmpwi).
struct Flags { unsigned int v; bool Has(unsigned m) const { return (v & m) != 0; } };
}

int CPlayerObject::PickUpNearbyCarryableActor() {
    int result = 0;
    // Frame spacer (fn_8019c3c8 lever): its address escapes after the
    // iterator's, so purge_addressof places it at 16(r1) -> 56-byte frame;
    // flow then deletes the dead acc cycle.
    long long spacer;
    int acc = 0, acc2 = 0;
    CActor* chosen = 0;
    float best = lbl_8027A724;
    if (((Flags*)(&m_allowedActions))->Has(0x1000)) {
        CLevel* level = m_level;
        const CActorTree* tree = reinterpret_cast<const CActorTree*>(level->m_actors);

        for (CActorTree::CIterator it(tree); it.HasMore(); fn_802256C0(&it)) {
            CActor* actor = static_cast<CActor*>(*it);
            if (actor != this && CanCarryActor(*actor)) {
                if (chosen == 0) {
                    chosen = actor;
                    best = fn_800D5650(*chosen);
                } else {
                    float d = fn_800D5650(*actor);
                    float ad = d < lbl_8027A724 ? -d : d;
                    float ab = best < lbl_8027A724 ? -best : best;
                    if (ad < ab) {
                        chosen = actor;
                        best = d;
                    }
                }
            }
        }
        acc = acc2 + ((char*)&spacer)[4];
        acc2 = acc;
    }
    if (chosen != 0) {
        LiftActor(chosen);
        result = 1;
    }
    return result;
}

extern "C" {
}
