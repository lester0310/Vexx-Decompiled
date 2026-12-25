

#include "game/player.hpp"

struct CActorTree {
    struct CIterator {
        CActor* m_node;
        bool HasMore() const { return m_node != 0; }
        CActor* operator*() const { return m_node; }
    };
};

extern "C" {
void clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(void*);
void push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(void*, void*);
void fn_802256C0(void*);

}

void CPlayerObject::InitializePoleActorList() {
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(unknown2688);

    CLevel* level = m_level;
    CActorSiblings* tree = reinterpret_cast<CActorSiblings*>(level->m_actors);

    CActor* r11 = 0;
    if (tree->m_count != 0) {
        r11 = *(CActor**)tree;
    }

    CActorTree::CIterator it;
    it.m_node = r11;
    CActor* actor;

    while (it.HasMore()) {
        CActor* cur = it.m_node;
        int flag = 1;
        actor = cur;
        int f = cur->m_kinds;
        if (!(f & 0x20000000)) flag = 0;
        if (flag) push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(unknown2688, &actor);
        fn_802256C0(&it);
    }
}
