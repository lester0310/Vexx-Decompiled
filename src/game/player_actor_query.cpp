struct CActor {
    char pad[52];
    int m_flags;
};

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

void InitializePoleActorList__13CPlayerObjectFv(char* player) {
    clear__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__Fv(player + 0xA80);

    char* level = *(char**)(player + 0x58);
    char* tree = *(char**)(level + 0xAC);

    CActor* r11 = 0;
    if (*(int*)(tree + 8) != 0) {
        r11 = *(CActor**)tree;
    }

    CActorTree::CIterator it;
    it.m_node = r11;
    CActor* actor;

    while (it.HasMore()) {
        CActor* cur = it.m_node;
        int flag = 1;
        actor = cur;
        int f = cur->m_flags;
        if (!(f & 0x20000000)) flag = 0;
        if (flag) push_back__Q25x_stdt6vector2ZP6CActorZQ25x_stdt9allocator1ZP6CActorRCP6CActor(player + 0xA80, &actor);
        fn_802256C0(&it);
    }
}
}
