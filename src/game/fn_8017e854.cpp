#include "game/player.hpp"

class CActorTree {
public:
    void* m_root;
    int pad;
    int m_count;

    class CConstDeepIterator {
    public:
        CActor* m_node;
        CConstDeepIterator(const CActorTree* tree)
            : m_node(tree->m_count != 0 ? (CActor*)tree->m_root : 0) {}

        bool HasMore() const { return m_node != 0; }
        CActor* operator*() const { return m_node; }
    };
};

extern "C" {
void __pp__Q210CActorTree18CConstDeepIteratorFv(void* self);

}

int CPlayerObject::ActivateNearbyInteractiveActor() {
    CLevel* level = m_level;
    const CActorTree* tree = reinterpret_cast<const CActorTree*>(level->m_actors);
    for (CActorTree::CConstDeepIterator it(tree); it.HasMore();) {
        CActor* actor = *it;
        if (actor->m_isOn != 0) {
            int canCarry = 1;
            if ((actor->unknown56 & 2) == 0) {
                canCarry = 0;
            }
            if (canCarry) {
                if (ActorProximityAllowsActivation(*actor)) {
                    actor->HandleCause(0x24, this, 0);
                    return 1;
                }
            }
        }
        __pp__Q210CActorTree18CConstDeepIteratorFv(&it);
    }
    return 0;
}
